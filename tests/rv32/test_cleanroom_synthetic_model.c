#include "cleanroom_synthetic_model.h"

#include <stdint.h>

int main(void)
{
    static int32_t cache[CR_MODEL_KV_CACHE_WORDS];
    const cr_synthetic_model_view view = {
        .token_limit = 4,
        .numerical_profile = CR_MODEL_NUMERICAL_PROFILE_Q20_V1,
    };
    cr_synthetic_model_state state;
    cr_synthetic_step_result result = { 7, 9 };
    uint32_t index;

    if (cr_synthetic_model_state_init(&state, &view, cache,
                                      CR_MODEL_KV_CACHE_WORDS) != CR_MODEL_OK) {
        return 1;
    }
    if (cr_synthetic_model_step(&state, 4, &result) !=
        CR_MODEL_TOKEN_OUT_OF_RANGE) {
        return 2;
    }
    if (state.accepted_positions != 0 || cache[0] != 0 ||
        result.accepted_position != 7 || result.synthetic_score_q20 != 9) {
        return 3;
    }
    for (index = 0; index < CR_MODEL_CONTEXT_CAPACITY; index++) {
        if (cr_synthetic_model_step(&state, index % view.token_limit, &result) !=
            CR_MODEL_OK) {
            return 4;
        }
    }
    if (state.accepted_positions != CR_MODEL_CONTEXT_CAPACITY) {
        return 5;
    }
    if (cr_synthetic_model_step(&state, 0, &result) !=
        CR_MODEL_CAPACITY_EXHAUSTED) {
        return 6;
    }
    cr_synthetic_model_state_reset(&state);
    if (state.accepted_positions != 0) {
        return 7;
    }
    for (index = 0; index < CR_MODEL_KV_CACHE_WORDS; index++) {
        if (cache[index] != 0) {
            return 8;
        }
    }
    return 0;
}
