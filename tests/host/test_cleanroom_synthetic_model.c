#include "cleanroom_synthetic_model.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int failures;

static void expect_status(const char *name, cr_model_status actual,
                          cr_model_status expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %d, expected %d\n", name,
                (int)actual, (int)expected);
        failures++;
    }
}

static void expect_u32(const char *name, uint32_t actual, uint32_t expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %lu, expected %lu\n", name,
                (unsigned long)actual, (unsigned long)expected);
        failures++;
    }
}

static void expect_unchanged(const char *name, const int32_t *actual,
                             const int32_t *expected)
{
    if (memcmp(actual, expected, CR_MODEL_KV_CACHE_BYTES) != 0) {
        fprintf(stderr, "%s: cache changed\n", name);
        failures++;
    }
}

int main(void)
{
    static int32_t cache[CR_MODEL_KV_CACHE_WORDS];
    static int32_t snapshot[CR_MODEL_KV_CACHE_WORDS];
    const cr_synthetic_model_view view = {
        .token_limit = 8,
        .numerical_profile = CR_MODEL_NUMERICAL_PROFILE_Q20_V1,
    };
    cr_synthetic_model_state state;
    cr_synthetic_step_result result = { 77, 88 };
    cr_synthetic_step_result saved_result;
    uint32_t index;

    expect_status("init wrong size",
                  cr_synthetic_model_state_init(&state, &view, cache,
                                                CR_MODEL_KV_CACHE_WORDS - 1),
                  CR_MODEL_INVALID_ARGUMENT);
    expect_u32("uninitialized position",
               cr_synthetic_model_accepted_positions(&state), 0);

    expect_status("init", cr_synthetic_model_state_init(&state, &view, cache,
                                                           CR_MODEL_KV_CACHE_WORDS),
                  CR_MODEL_OK);
    expect_u32("initial position", cr_synthetic_model_accepted_positions(&state),
               0);

    memset(snapshot, 0, sizeof(snapshot));
    saved_result = result;
    expect_status("invalid token", cr_synthetic_model_step(&state, 8, &result),
                  CR_MODEL_TOKEN_OUT_OF_RANGE);
    expect_u32("invalid token position",
               cr_synthetic_model_accepted_positions(&state), 0);
    expect_unchanged("invalid token", cache, snapshot);
    if (memcmp(&result, &saved_result, sizeof(result)) != 0) {
        fprintf(stderr, "invalid token: result changed\n");
        failures++;
    }

    expect_status("first step", cr_synthetic_model_step(&state, 3, &result),
                  CR_MODEL_OK);
    expect_u32("first step position", result.accepted_position, 0);
    expect_u32("first state position", cr_synthetic_model_accepted_positions(&state),
               1);
    expect_u32("first cache word", (uint32_t)cache[0], 1048579u);

    for (index = 1; index < CR_MODEL_CONTEXT_CAPACITY; index++) {
        expect_status("fill capacity", cr_synthetic_model_step(&state, index % 8,
                                                                 &result),
                      CR_MODEL_OK);
    }
    expect_u32("full position", cr_synthetic_model_accepted_positions(&state),
               CR_MODEL_CONTEXT_CAPACITY);
    memcpy(snapshot, cache, sizeof(snapshot));
    saved_result = result;
    expect_status("capacity failure", cr_synthetic_model_step(&state, 0, &result),
                  CR_MODEL_CAPACITY_EXHAUSTED);
    expect_u32("capacity failure position",
               cr_synthetic_model_accepted_positions(&state),
               CR_MODEL_CONTEXT_CAPACITY);
    expect_unchanged("capacity failure", cache, snapshot);
    if (memcmp(&result, &saved_result, sizeof(result)) != 0) {
        fprintf(stderr, "capacity failure: result changed\n");
        failures++;
    }

    cr_synthetic_model_state_reset(&state);
    expect_u32("reset position", cr_synthetic_model_accepted_positions(&state), 0);
    memset(snapshot, 0, sizeof(snapshot));
    expect_unchanged("reset cache", cache, snapshot);
    expect_status("reset deterministic step", cr_synthetic_model_step(&state, 3,
                                                                         &result),
                  CR_MODEL_OK);
    expect_u32("reset deterministic score", (uint32_t)result.synthetic_score_q20,
               1048579u);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_synthetic_model: PASS");
    return 0;
}
