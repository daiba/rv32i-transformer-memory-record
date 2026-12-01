#ifndef CLEANROOM_SYNTHETIC_RUNNER_H
#define CLEANROOM_SYNTHETIC_RUNNER_H

#include "cleanroom_kv_cache.h"
#include "cleanroom_q20_classifier.h"
#include "cleanroom_q20_layer.h"
#include "cleanroom_q20_embedding.h"

#include <stddef.h>
#include <stdint.h>

#define CR_SYNTHETIC_RUNNER_PROFILE_Q20_DENSE_V1 1u
#define CR_SYNTHETIC_RUNNER_WORKSPACE_Q20_DENSE_V1 1u

typedef enum {
    CR_SYNTHETIC_RUNNER_OK = 0,
    CR_SYNTHETIC_RUNNER_INVALID_ARGUMENT,
    CR_SYNTHETIC_RUNNER_UNSUPPORTED_PROFILE,
    CR_SYNTHETIC_RUNNER_TOKEN_OUT_OF_RANGE,
    CR_SYNTHETIC_RUNNER_CAPACITY_EXHAUSTED,
    CR_SYNTHETIC_RUNNER_EMBEDDING_FAILURE,
    CR_SYNTHETIC_RUNNER_LAYER_FAILURE,
    CR_SYNTHETIC_RUNNER_CLASSIFIER_FAILURE,
} cr_synthetic_runner_status;

typedef struct {
    uint32_t vocabulary_size;
    uint32_t dimension;
    uint32_t hidden_dimension;
    uint32_t layer_count;
    uint32_t kv_dimension;
    uint32_t numerical_profile;
    uint32_t workspace_profile;
    uint32_t workspace_activation_words;
    uint32_t workspace_hidden_words;
    uint32_t workspace_score_words;
    cr_model_q20_tensor embedding;
    cr_model_projection classifier;
    const cr_model_layer_view *layers;
} cr_synthetic_runner_view;

/* All storage is supplied by the caller and reused on each step. */
typedef struct {
    int32_t *activation;
    int32_t *next_activation;
    int32_t *attention_norm;
    int32_t *query;
    int32_t *key;
    int32_t *value;
    int32_t *scores;
    int32_t *probabilities;
    int32_t *attention;
    int32_t *attention_workspace;
    int32_t *ffn_norm;
    int32_t *hidden_a;
    int32_t *hidden_b;
    int32_t *ffn_workspace;
    int32_t *classifier_scores;
} cr_synthetic_runner_workspace;

typedef struct {
    const cr_synthetic_runner_view *view;
    cr_synthetic_runner_workspace workspace;
    cr_kv_cache cache;
    uint32_t accepted_positions;
    uint32_t initialized;
} cr_synthetic_runner_state;

typedef struct {
    uint32_t accepted_position;
    uint32_t token_id;
} cr_synthetic_runner_result;

cr_synthetic_runner_status cr_synthetic_runner_init(
    cr_synthetic_runner_state *state, const cr_synthetic_runner_view *view,
    const cr_synthetic_runner_workspace *workspace, int32_t *cache_words,
    size_t cache_word_count);
void cr_synthetic_runner_reset(cr_synthetic_runner_state *state);
cr_synthetic_runner_status cr_synthetic_runner_step(
    cr_synthetic_runner_state *state, uint32_t token_id,
    cr_synthetic_runner_result *result);

#endif /* CLEANROOM_SYNTHETIC_RUNNER_H */
