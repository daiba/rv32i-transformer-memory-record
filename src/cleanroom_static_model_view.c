#include "cleanroom_static_model_view.h"

#include <stdint.h>

static int multiply_size(size_t a, size_t b, size_t *out)
{
    if (a != 0 && b > SIZE_MAX / a) {
        return 0;
    }
    *out = a * b;
    return 1;
}

static int aligned_q20_pointer(const void *pointer)
{
    return pointer != 0 && ((uintptr_t)pointer % _Alignof(int32_t)) == 0;
}

static cr_model_view_status validate_q20_tensor(const cr_model_q20_tensor *tensor,
                                                uint32_t rows, uint32_t columns)
{
    size_t elements;
    size_t bytes;

    if (tensor == 0 || !aligned_q20_pointer(tensor->data) || tensor->rows != rows ||
        tensor->columns != columns) {
        return CR_MODEL_VIEW_INVALID_TENSOR;
    }
    if (!multiply_size(rows, columns, &elements) ||
        !multiply_size(elements, sizeof(int32_t), &bytes)) {
        return CR_MODEL_VIEW_SIZE_OVERFLOW;
    }
    return tensor->bytes == bytes ? CR_MODEL_VIEW_OK : CR_MODEL_VIEW_INVALID_TENSOR;
}

static cr_model_view_status validate_projection(
    const cr_model_projection *projection, uint32_t input_dim, uint32_t output_dim)
{
    size_t elements;
    size_t bytes;

    if (projection == 0 || projection->encoding_profile !=
                               CR_MODEL_VIEW_DENSE_Q20_V1) {
        return CR_MODEL_VIEW_UNSUPPORTED_PROFILE;
    }
    if (!aligned_q20_pointer(projection->data) ||
        projection->input_dim != input_dim || projection->output_dim != output_dim) {
        return CR_MODEL_VIEW_INVALID_TENSOR;
    }
    if (!multiply_size(input_dim, output_dim, &elements) ||
        !multiply_size(elements, sizeof(int32_t), &bytes)) {
        return CR_MODEL_VIEW_SIZE_OVERFLOW;
    }
    return projection->bytes == bytes ? CR_MODEL_VIEW_OK :
                                        CR_MODEL_VIEW_INVALID_TENSOR;
}

static cr_model_view_status validate_layer(const cr_model_layer_view *layer,
                                           uint32_t dim, uint32_t hidden_dim,
                                           uint32_t kv_dim)
{
    cr_model_view_status status;

    if (layer == 0) {
        return CR_MODEL_VIEW_INVALID_ARGUMENT;
    }
    status = validate_q20_tensor(&layer->attention_rms_scale, dim, 1);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_projection(&layer->query, dim, dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_projection(&layer->key, dim, kv_dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_projection(&layer->value, dim, kv_dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_projection(&layer->output, dim, dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_q20_tensor(&layer->ffn_rms_scale, dim, 1);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_projection(&layer->ffn_input, dim, hidden_dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    status = validate_projection(&layer->ffn_gate, dim, hidden_dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    return validate_projection(&layer->ffn_output, hidden_dim, dim);
}

cr_model_view_status cr_model_static_view_kv_cache_bytes(
    const cr_model_static_view *view, size_t *out_bytes)
{
    size_t head_dim;
    size_t values_per_position;
    size_t total_values;

    if (view == 0 || out_bytes == 0 || view->n_heads == 0 ||
        view->n_kv_heads == 0 || view->dim == 0 ||
        view->dim % view->n_heads != 0) {
        return CR_MODEL_VIEW_INVALID_ARGUMENT;
    }
    head_dim = view->dim / view->n_heads;
    if (!multiply_size(head_dim, view->n_kv_heads, &values_per_position) ||
        !multiply_size(values_per_position, view->n_layers, &total_values) ||
        !multiply_size(total_values, view->runtime_context_capacity, &total_values) ||
        !multiply_size(total_values, 2, &total_values) ||
        !multiply_size(total_values, sizeof(int32_t), out_bytes)) {
        return CR_MODEL_VIEW_SIZE_OVERFLOW;
    }
    return CR_MODEL_VIEW_OK;
}

cr_model_view_status cr_model_static_view_validate(
    const cr_model_static_view *view)
{
    uint32_t kv_dim;
    uint32_t layer_index;
    cr_model_view_status status;

    if (view == 0 || view->vocab_size == 0 || view->dim == 0 ||
        view->hidden_dim == 0 || view->n_layers == 0 || view->n_heads == 0 ||
        view->n_kv_heads == 0 || view->max_artifact_context == 0 ||
        view->layers == 0 || view->token_embedding == 0 ||
        view->final_rms_scale == 0 || view->classifier == 0) {
        return CR_MODEL_VIEW_INVALID_ARGUMENT;
    }
    if (view->runtime_context_capacity != CR_MODEL_VIEW_RUNTIME_CONTEXT_CAPACITY ||
        view->dim % view->n_heads != 0 || view->n_heads % view->n_kv_heads != 0) {
        return CR_MODEL_VIEW_INVALID_SHAPE;
    }
    if (view->numerical_profile != CR_MODEL_VIEW_Q20_V1 ||
        view->activation_profile != CR_MODEL_VIEW_Q20_V1 ||
        view->classifier_score_profile != CR_MODEL_VIEW_Q20_V1) {
        return CR_MODEL_VIEW_UNSUPPORTED_PROFILE;
    }

    kv_dim = (view->dim / view->n_heads) * view->n_kv_heads;
    status = validate_q20_tensor(view->token_embedding, view->vocab_size,
                                 view->dim);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    for (layer_index = 0; layer_index < view->n_layers; layer_index++) {
        status = validate_layer(&view->layers[layer_index], view->dim,
                                view->hidden_dim, kv_dim);
        if (status != CR_MODEL_VIEW_OK) {
            return status;
        }
    }
    status = validate_q20_tensor(view->final_rms_scale, view->dim, 1);
    if (status != CR_MODEL_VIEW_OK) {
        return status;
    }
    return validate_projection(view->classifier, view->dim, view->vocab_size);
}
