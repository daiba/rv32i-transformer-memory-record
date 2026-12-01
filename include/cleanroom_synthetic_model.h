#ifndef CLEANROOM_SYNTHETIC_MODEL_H
#define CLEANROOM_SYNTHETIC_MODEL_H

#include <stddef.h>
#include <stdint.h>

#define CR_MODEL_CONTEXT_CAPACITY 16u
#define CR_MODEL_KV_CACHE_BYTES 65536u
#define CR_MODEL_KV_CACHE_WORDS (CR_MODEL_KV_CACHE_BYTES / sizeof(int32_t))
#define CR_MODEL_NUMERICAL_PROFILE_Q20_V1 1u

typedef enum {
    CR_MODEL_OK = 0,
    CR_MODEL_INVALID_ARGUMENT,
    CR_MODEL_TOKEN_OUT_OF_RANGE,
    CR_MODEL_CAPACITY_EXHAUSTED,
    CR_MODEL_UNSUPPORTED_PROFILE,
} cr_model_status;

typedef struct {
    uint32_t token_limit;
    uint32_t numerical_profile;
} cr_synthetic_model_view;

typedef struct {
    int32_t *kv_cache;
    size_t kv_cache_words;
    uint32_t accepted_positions;
    uint32_t initialized;
    const cr_synthetic_model_view *view;
} cr_synthetic_model_state;

typedef struct {
    uint32_t accepted_position;
    int32_t synthetic_score_q20;
} cr_synthetic_step_result;

cr_model_status cr_synthetic_model_state_init(
    cr_synthetic_model_state *state,
    const cr_synthetic_model_view *view,
    int32_t *kv_cache,
    size_t kv_cache_words);
void cr_synthetic_model_state_reset(cr_synthetic_model_state *state);
cr_model_status cr_synthetic_model_step(
    cr_synthetic_model_state *state,
    uint32_t token_id,
    cr_synthetic_step_result *result);
uint32_t cr_synthetic_model_accepted_positions(
    const cr_synthetic_model_state *state);

#endif /* CLEANROOM_SYNTHETIC_MODEL_H */
