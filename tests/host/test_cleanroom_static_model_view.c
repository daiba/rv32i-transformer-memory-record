#include "cleanroom_static_model_view.h"

#include <stdint.h>
#include <stdio.h>

static int failures;

static int32_t embedding[8];
static int32_t scale[4];
static int32_t query[16];
static int32_t key[8];
static int32_t value[8];
static int32_t output[16];
static int32_t ffn_input[32];
static int32_t ffn_gate[32];
static int32_t ffn_output[32];
static int32_t classifier[8];

static void expect_status(const char *name, cr_model_view_status actual,
                          cr_model_view_status expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %d, expected %d\n", name, (int)actual,
                (int)expected);
        failures++;
    }
}

int main(void)
{
    cr_model_layer_view layer = {
        .attention_rms_scale = { scale, 4, 1, sizeof(scale) },
        .query = { query, 4, 4, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(query) },
        .key = { key, 4, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(key) },
        .value = { value, 4, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(value) },
        .output = { output, 4, 4, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(output) },
        .ffn_rms_scale = { scale, 4, 1, sizeof(scale) },
        .ffn_input = { ffn_input, 4, 8, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(ffn_input) },
        .ffn_gate = { ffn_gate, 4, 8, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(ffn_gate) },
        .ffn_output = { ffn_output, 8, 4, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(ffn_output) },
    };
    cr_model_static_view view = {
        .vocab_size = 2,
        .dim = 4,
        .hidden_dim = 8,
        .n_layers = 1,
        .n_heads = 2,
        .n_kv_heads = 1,
        .max_artifact_context = 512,
        .runtime_context_capacity = CR_MODEL_VIEW_RUNTIME_CONTEXT_CAPACITY,
        .numerical_profile = CR_MODEL_VIEW_Q20_V1,
        .activation_profile = CR_MODEL_VIEW_Q20_V1,
        .classifier_score_profile = CR_MODEL_VIEW_Q20_V1,
        .token_embedding = &(cr_model_q20_tensor){ embedding, 2, 4, sizeof(embedding) },
        .layers = &layer,
        .final_rms_scale = &(cr_model_q20_tensor){ scale, 4, 1, sizeof(scale) },
        .classifier = &(cr_model_projection){ classifier, 4, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(classifier) },
    };
    size_t cache_bytes = 0;
    cr_model_projection saved_classifier;

    expect_status("valid view", cr_model_static_view_validate(&view),
                  CR_MODEL_VIEW_OK);
    expect_status("cache bytes", cr_model_static_view_kv_cache_bytes(&view,
                                                                       &cache_bytes),
                  CR_MODEL_VIEW_OK);
    if (cache_bytes != 256) {
        fprintf(stderr, "cache bytes: got %lu, expected 256\n",
                (unsigned long)cache_bytes);
        failures++;
    }

    view.runtime_context_capacity = 15;
    expect_status("wrong runtime context", cr_model_static_view_validate(&view),
                  CR_MODEL_VIEW_INVALID_SHAPE);
    view.runtime_context_capacity = CR_MODEL_VIEW_RUNTIME_CONTEXT_CAPACITY;

    saved_classifier = *view.classifier;
    ((cr_model_projection *)view.classifier)->bytes--;
    expect_status("wrong classifier bytes", cr_model_static_view_validate(&view),
                  CR_MODEL_VIEW_INVALID_TENSOR);
    *(cr_model_projection *)view.classifier = saved_classifier;

    ((cr_model_projection *)view.classifier)->encoding_profile = 2;
    expect_status("unsupported projection", cr_model_static_view_validate(&view),
                  CR_MODEL_VIEW_UNSUPPORTED_PROFILE);
    *(cr_model_projection *)view.classifier = saved_classifier;

    view.n_heads = 3;
    expect_status("invalid head shape", cr_model_static_view_validate(&view),
                  CR_MODEL_VIEW_INVALID_SHAPE);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_static_model_view: PASS");
    return 0;
}
