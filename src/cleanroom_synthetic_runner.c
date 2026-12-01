#include "cleanroom_synthetic_runner.h"

#include <stddef.h>

static void copy_workspace(cr_synthetic_runner_workspace *destination,
                           const cr_synthetic_runner_workspace *source)
{
    destination->activation = source->activation;
    destination->next_activation = source->next_activation;
    destination->attention_norm = source->attention_norm;
    destination->query = source->query;
    destination->key = source->key;
    destination->value = source->value;
    destination->scores = source->scores;
    destination->probabilities = source->probabilities;
    destination->attention = source->attention;
    destination->attention_workspace = source->attention_workspace;
    destination->ffn_norm = source->ffn_norm;
    destination->hidden_a = source->hidden_a;
    destination->hidden_b = source->hidden_b;
    destination->ffn_workspace = source->ffn_workspace;
    destination->classifier_scores = source->classifier_scores;
}

static int workspace_is_valid(const cr_synthetic_runner_workspace *workspace)
{
    return workspace != 0 && workspace->activation != 0 &&
           workspace->next_activation != 0 && workspace->attention_norm != 0 &&
           workspace->query != 0 && workspace->key != 0 &&
           workspace->value != 0 && workspace->scores != 0 &&
           workspace->probabilities != 0 && workspace->attention != 0 &&
           workspace->attention_workspace != 0 && workspace->ffn_norm != 0 &&
           workspace->hidden_a != 0 && workspace->hidden_b != 0 &&
           workspace->ffn_workspace != 0 && workspace->classifier_scores != 0;
}

static int tensor_matches(const cr_model_q20_tensor *tensor, uint32_t rows,
                          uint32_t columns)
{
    return tensor != 0 && tensor->data != 0 && tensor->rows == rows &&
           tensor->columns == columns &&
           tensor->bytes == (size_t)rows * columns * sizeof(int32_t);
}

static int projection_matches(const cr_model_projection *projection,
                              uint32_t input_dim, uint32_t output_dim)
{
    return projection != 0 && projection->data != 0 &&
           projection->encoding_profile == CR_MODEL_VIEW_DENSE_Q20_V1 &&
           projection->input_dim == input_dim && projection->output_dim == output_dim &&
           projection->bytes == (size_t)input_dim * output_dim * sizeof(int32_t);
}

static int layer_matches(const cr_model_layer_view *layer,
                         const cr_synthetic_runner_view *view)
{
    return tensor_matches(&layer->attention_rms_scale, view->dimension, 1) &&
           projection_matches(&layer->query, view->dimension, view->kv_dimension) &&
           projection_matches(&layer->key, view->dimension, view->kv_dimension) &&
           projection_matches(&layer->value, view->dimension, view->kv_dimension) &&
           projection_matches(&layer->output, view->kv_dimension, view->dimension) &&
           tensor_matches(&layer->ffn_rms_scale, view->dimension, 1) &&
           projection_matches(&layer->ffn_input, view->dimension,
                              view->hidden_dimension) &&
           projection_matches(&layer->ffn_gate, view->dimension,
                              view->hidden_dimension) &&
           projection_matches(&layer->ffn_output, view->hidden_dimension,
                              view->dimension);
}

static int view_is_valid(const cr_synthetic_runner_view *view)
{
    uint32_t index;

    if (view == 0 || view->numerical_profile != CR_SYNTHETIC_RUNNER_PROFILE_Q20_DENSE_V1 ||
        view->workspace_profile != CR_SYNTHETIC_RUNNER_WORKSPACE_Q20_DENSE_V1 ||
        view->vocabulary_size == 0 || view->dimension == 0 ||
        view->hidden_dimension == 0 || view->layer_count == 0 ||
        view->kv_dimension == 0 || view->workspace_activation_words != view->dimension ||
        view->workspace_hidden_words != view->hidden_dimension ||
        view->workspace_score_words != CR_KV_CACHE_CAPACITY || view->layers == 0 ||
        !tensor_matches(&view->embedding, view->vocabulary_size, view->dimension) ||
        !projection_matches(&view->classifier, view->dimension,
                            view->vocabulary_size)) {
        return 0;
    }
    for (index = 0; index < view->layer_count; index++) {
        if (!layer_matches(&view->layers[index], view)) {
            return 0;
        }
    }
    return 1;
}

static int state_is_valid(const cr_synthetic_runner_state *state)
{
    return state != 0 && state->initialized != 0 && view_is_valid(state->view) &&
           workspace_is_valid(&state->workspace) && state->cache.words != 0;
}

static void rollback_position(cr_synthetic_runner_state *state, uint32_t position)
{
    uint32_t layer;

    for (layer = 0; layer < state->view->layer_count; layer++) {
        (void)cr_kv_cache_clear_entry(&state->cache, layer, position);
    }
}

cr_synthetic_runner_status cr_synthetic_runner_init(
    cr_synthetic_runner_state *state, const cr_synthetic_runner_view *view,
    const cr_synthetic_runner_workspace *workspace, int32_t *cache_words,
    size_t cache_word_count)
{
    if (state == 0 || !view_is_valid(view) || !workspace_is_valid(workspace)) {
        return CR_SYNTHETIC_RUNNER_INVALID_ARGUMENT;
    }
    if (cr_kv_cache_init(&state->cache, cache_words, cache_word_count,
                         view->layer_count, view->kv_dimension) != CR_KV_OK) {
        return CR_SYNTHETIC_RUNNER_INVALID_ARGUMENT;
    }
    state->view = view;
    copy_workspace(&state->workspace, workspace);
    state->accepted_positions = 0;
    state->initialized = 1;
    return CR_SYNTHETIC_RUNNER_OK;
}

void cr_synthetic_runner_reset(cr_synthetic_runner_state *state)
{
    if (!state_is_valid(state)) {
        return;
    }
    cr_kv_cache_reset(&state->cache);
    state->accepted_positions = 0;
}

cr_synthetic_runner_status cr_synthetic_runner_step(
    cr_synthetic_runner_state *state, uint32_t token_id,
    cr_synthetic_runner_result *result)
{
    const int32_t *input;
    int32_t *output;
    uint32_t layer_index;
    uint32_t position;
    uint32_t predicted_token;
    cr_q20_embedding_status embedding_status;
    cr_q20_classifier_status classifier_status;

    if (!state_is_valid(state) || result == 0) {
        return CR_SYNTHETIC_RUNNER_INVALID_ARGUMENT;
    }
    if (token_id >= state->view->vocabulary_size) {
        return CR_SYNTHETIC_RUNNER_TOKEN_OUT_OF_RANGE;
    }
    if (state->accepted_positions >= CR_KV_CACHE_CAPACITY) {
        return CR_SYNTHETIC_RUNNER_CAPACITY_EXHAUSTED;
    }

    position = state->accepted_positions;
    embedding_status = cr_q20_embedding_lookup(&state->view->embedding, token_id,
                                                state->workspace.activation);
    if (embedding_status != CR_Q20_EMBEDDING_OK) {
        return CR_SYNTHETIC_RUNNER_EMBEDDING_FAILURE;
    }

    input = state->workspace.activation;
    output = state->workspace.next_activation;
    for (layer_index = 0; layer_index < state->view->layer_count; layer_index++) {
        const cr_model_layer_view *layer = &state->view->layers[layer_index];
        if (cr_q20_layer_apply(input, state->view->dimension,
                               &layer->attention_rms_scale, &layer->query,
                               &layer->key, &layer->value, &layer->output,
                               &state->cache, layer_index, position,
                               &layer->ffn_rms_scale, &layer->ffn_input,
                               &layer->ffn_gate, &layer->ffn_output,
                               state->workspace.attention_norm,
                               state->workspace.query, state->workspace.key,
                               state->workspace.value, state->workspace.scores,
                               state->workspace.probabilities,
                               state->workspace.attention,
                               state->workspace.attention_workspace,
                               state->workspace.ffn_norm,
                               state->workspace.hidden_a,
                               state->workspace.hidden_b,
                               state->workspace.ffn_workspace, output) !=
            CR_Q20_LAYER_OK) {
            rollback_position(state, position);
            return CR_SYNTHETIC_RUNNER_LAYER_FAILURE;
        }
        input = output;
        output = (output == state->workspace.activation) ?
                     state->workspace.next_activation : state->workspace.activation;
    }

    classifier_status = cr_q20_classifier_predict(&state->view->classifier, input,
                                                   state->workspace.classifier_scores,
                                                   &predicted_token);
    if (classifier_status != CR_Q20_CLASSIFIER_OK) {
        rollback_position(state, position);
        return CR_SYNTHETIC_RUNNER_CLASSIFIER_FAILURE;
    }

    state->accepted_positions = position + 1u;
    result->accepted_position = position;
    result->token_id = predicted_token;
    return CR_SYNTHETIC_RUNNER_OK;
}
