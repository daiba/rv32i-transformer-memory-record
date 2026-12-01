#include "cleanroom_synthetic_runner.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define Q20 INT32_C(1048576)
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static const int32_t embedding_data[] = { Q20, 2 * Q20 };
static const int32_t one[] = { Q20 };
static const int32_t classifier_data[] = { Q20, Q20 };
static const cr_model_layer_view layers[] = {{
    { one, 1, 1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
    { one, 1, 1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
    { one, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(one) },
}};
static const cr_synthetic_runner_view view = {
    2, 1, 1, 1, 1, CR_SYNTHETIC_RUNNER_PROFILE_Q20_DENSE_V1,
    CR_SYNTHETIC_RUNNER_WORKSPACE_Q20_DENSE_V1, 1, 1, 16,
    { embedding_data, 2, 1, sizeof(embedding_data) },
    { classifier_data, 1, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(classifier_data) },
    layers
};
static const int32_t excessive_weight[] = { 17 * Q20 };
static const cr_model_layer_view failing_layers[] = {
    {{one,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)},
     {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,sizeof(one)},
     {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}},
    {{one,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)},
     {one,1,1,1,sizeof(one)}, {excessive_weight,1,1,1,sizeof(excessive_weight)},
     {one,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)},
     {one,1,1,1,sizeof(one)}}
};
static const cr_synthetic_runner_view failing_view = {
    2, 1, 1, 2, 1, CR_SYNTHETIC_RUNNER_PROFILE_Q20_DENSE_V1,
    CR_SYNTHETIC_RUNNER_WORKSPACE_Q20_DENSE_V1, 1, 1, 16,
    { embedding_data, 2, 1, sizeof(embedding_data) },
    { classifier_data, 1, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(classifier_data) },
    failing_layers
};

int main(void)
{
    int32_t cache[64];
    int32_t cache_before[64];
    int32_t activation[1], next_activation[1], attention_norm[1], query[1];
    int32_t key[1], value[1], scores[16], probabilities[16], attention[1];
    int32_t attention_workspace[1], ffn_norm[1], hidden_a[1], hidden_b[1];
    int32_t ffn_workspace[1], classifier_scores[2];
    int32_t tie_scores[] = { 7, 9, 9, 3 };
    cr_synthetic_runner_workspace workspace = {
        activation, next_activation, attention_norm, query, key, value, scores,
        probabilities, attention, attention_workspace, ffn_norm, hidden_a,
        hidden_b, ffn_workspace, classifier_scores
    };
    cr_synthetic_runner_state state;
    cr_synthetic_runner_result first = { 99, 99 };
    cr_synthetic_runner_result repeated = { 99, 99 };
    cr_synthetic_runner_result unchanged = { 17, 19 };
    uint32_t best = 99;
    uint32_t index;

    CHECK(cr_q20_argmax_lowest(tie_scores, 4, &best) == CR_Q20_CLASSIFIER_OK);
    CHECK(best == 1);
    CHECK(cr_synthetic_runner_init(&state, &view, &workspace, cache, 32) ==
          CR_SYNTHETIC_RUNNER_OK);
    CHECK(cr_synthetic_runner_step(&state, 0, &first) == CR_SYNTHETIC_RUNNER_OK);
    CHECK(first.accepted_position == 0 && first.token_id == 0);
    CHECK(cr_synthetic_runner_step(&state, 1, &repeated) == CR_SYNTHETIC_RUNNER_OK);
    CHECK(repeated.accepted_position == 1 && repeated.token_id == 0);

    memcpy(cache_before, cache, sizeof(cache));
    CHECK(cr_synthetic_runner_step(&state, 2, &unchanged) ==
          CR_SYNTHETIC_RUNNER_TOKEN_OUT_OF_RANGE);
    CHECK(unchanged.accepted_position == 17 && unchanged.token_id == 19);
    CHECK(memcmp(cache, cache_before, sizeof(cache)) == 0);
    CHECK(state.accepted_positions == 2);

    cr_synthetic_runner_reset(&state);
    CHECK(cr_synthetic_runner_step(&state, 0, &repeated) == CR_SYNTHETIC_RUNNER_OK);
    CHECK(repeated.accepted_position == first.accepted_position &&
          repeated.token_id == first.token_id);
    for (index = 1; index < CR_KV_CACHE_CAPACITY; index++) {
        CHECK(cr_synthetic_runner_step(&state, 0, &repeated) ==
              CR_SYNTHETIC_RUNNER_OK);
    }
    memcpy(cache_before, cache, sizeof(cache));
    CHECK(cr_synthetic_runner_step(&state, 0, &unchanged) ==
          CR_SYNTHETIC_RUNNER_CAPACITY_EXHAUSTED);
    CHECK(memcmp(cache, cache_before, sizeof(cache)) == 0);
    CHECK(unchanged.accepted_position == 17 && unchanged.token_id == 19);

    CHECK(cr_synthetic_runner_init(&state, &failing_view, &workspace, cache, 64) ==
          CR_SYNTHETIC_RUNNER_OK);
    CHECK(cr_synthetic_runner_step(&state, 0, &unchanged) ==
          CR_SYNTHETIC_RUNNER_LAYER_FAILURE);
    CHECK(state.accepted_positions == 0);
    for (index = 0; index < 32; index++) {
        CHECK(cache[index] == 0);
    }
    CHECK(unchanged.accepted_position == 17 && unchanged.token_id == 19);
    puts("cleanroom_synthetic_runner: PASS");
    return 0;
}
