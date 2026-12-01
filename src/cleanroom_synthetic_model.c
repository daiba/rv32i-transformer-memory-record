#include "cleanroom_synthetic_model.h"

#define CR_VALUES_PER_POSITION \
    (CR_MODEL_KV_CACHE_WORDS / CR_MODEL_CONTEXT_CAPACITY)

static void clear_bytes(void *destination, size_t count)
{
    unsigned char *cursor = destination;

    while (count != 0) {
        *cursor++ = 0;
        count--;
    }
}

static int state_is_valid(const cr_synthetic_model_state *state)
{
    return state != 0 && state->initialized != 0 && state->view != 0 &&
           state->kv_cache != 0 &&
           state->kv_cache_words == CR_MODEL_KV_CACHE_WORDS;
}

cr_model_status cr_synthetic_model_state_init(
    cr_synthetic_model_state *state,
    const cr_synthetic_model_view *view,
    int32_t *kv_cache,
    size_t kv_cache_words)
{
    if (state == 0) {
        return CR_MODEL_INVALID_ARGUMENT;
    }

    clear_bytes(state, sizeof(*state));
    if (view == 0 || kv_cache == 0 ||
        kv_cache_words != CR_MODEL_KV_CACHE_WORDS || view->token_limit == 0) {
        return CR_MODEL_INVALID_ARGUMENT;
    }
    if (view->numerical_profile != CR_MODEL_NUMERICAL_PROFILE_Q20_V1) {
        return CR_MODEL_UNSUPPORTED_PROFILE;
    }

    state->kv_cache = kv_cache;
    state->kv_cache_words = kv_cache_words;
    state->view = view;
    state->initialized = 1;
    cr_synthetic_model_state_reset(state);
    return CR_MODEL_OK;
}

void cr_synthetic_model_state_reset(cr_synthetic_model_state *state)
{
    if (!state_is_valid(state)) {
        return;
    }
    clear_bytes(state->kv_cache,
                state->kv_cache_words * sizeof(*state->kv_cache));
    state->accepted_positions = 0;
}

cr_model_status cr_synthetic_model_step(
    cr_synthetic_model_state *state,
    uint32_t token_id,
    cr_synthetic_step_result *result)
{
    uint32_t position;
    size_t offset;
    size_t index;
    int32_t value;

    if (!state_is_valid(state) || result == 0) {
        return CR_MODEL_INVALID_ARGUMENT;
    }
    if (token_id >= state->view->token_limit) {
        return CR_MODEL_TOKEN_OUT_OF_RANGE;
    }
    if (state->accepted_positions >= CR_MODEL_CONTEXT_CAPACITY) {
        return CR_MODEL_CAPACITY_EXHAUSTED;
    }

    position = state->accepted_positions;
    offset = (size_t)position * CR_VALUES_PER_POSITION;
    value = (int32_t)((position + 1u) * 1048576u + token_id);
    for (index = 0; index < CR_VALUES_PER_POSITION; index++) {
        state->kv_cache[offset + index] = value;
    }

    state->accepted_positions = position + 1u;
    result->accepted_position = position;
    result->synthetic_score_q20 = value;
    return CR_MODEL_OK;
}

uint32_t cr_synthetic_model_accepted_positions(
    const cr_synthetic_model_state *state)
{
    if (!state_is_valid(state)) {
        return 0;
    }
    return state->accepted_positions;
}
