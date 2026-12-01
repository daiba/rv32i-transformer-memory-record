#ifndef CLEANROOM_STATIC_MODEL_VIEW_H
#define CLEANROOM_STATIC_MODEL_VIEW_H

#include <stddef.h>
#include <stdint.h>

#define CR_MODEL_VIEW_RUNTIME_CONTEXT_CAPACITY 16u
#define CR_MODEL_VIEW_Q20_V1 1u
#define CR_MODEL_VIEW_DENSE_Q20_V1 1u

typedef enum {
    CR_MODEL_VIEW_OK = 0,
    CR_MODEL_VIEW_INVALID_ARGUMENT,
    CR_MODEL_VIEW_UNSUPPORTED_PROFILE,
    CR_MODEL_VIEW_INVALID_SHAPE,
    CR_MODEL_VIEW_INVALID_TENSOR,
    CR_MODEL_VIEW_SIZE_OVERFLOW,
} cr_model_view_status;

typedef struct {
    const int32_t *data;
    uint32_t rows;
    uint32_t columns;
    size_t bytes;
} cr_model_q20_tensor;

typedef struct {
    const void *data;
    uint32_t input_dim;
    uint32_t output_dim;
    uint32_t encoding_profile;
    size_t bytes;
} cr_model_projection;

typedef struct {
    cr_model_q20_tensor attention_rms_scale;
    cr_model_projection query;
    cr_model_projection key;
    cr_model_projection value;
    cr_model_projection output;
    cr_model_q20_tensor ffn_rms_scale;
    cr_model_projection ffn_input;
    cr_model_projection ffn_gate;
    cr_model_projection ffn_output;
} cr_model_layer_view;

typedef struct {
    uint32_t vocab_size;
    uint32_t dim;
    uint32_t hidden_dim;
    uint32_t n_layers;
    uint32_t n_heads;
    uint32_t n_kv_heads;
    uint32_t max_artifact_context;
    uint32_t runtime_context_capacity;
    uint32_t numerical_profile;
    uint32_t activation_profile;
    uint32_t classifier_score_profile;
    const cr_model_q20_tensor *token_embedding;
    const cr_model_layer_view *layers;
    const cr_model_q20_tensor *final_rms_scale;
    const cr_model_projection *classifier;
} cr_model_static_view;

cr_model_view_status cr_model_static_view_validate(
    const cr_model_static_view *view);
cr_model_view_status cr_model_static_view_kv_cache_bytes(
    const cr_model_static_view *view, size_t *out_bytes);

#endif /* CLEANROOM_STATIC_MODEL_VIEW_H */
