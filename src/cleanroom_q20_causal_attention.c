#include "cleanroom_q20_causal_attention.h"
#include "cleanroom_q20_softmax.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#define Q20 INT64_C(1048576)
#define MAX_POSITIONS 16u
#define MAX_DIM 4096u
static int32_t sat(int64_t v) { if (v > INT32_MAX) return INT32_MAX; if (v < INT32_MIN) return INT32_MIN; return (int32_t)v; }
cr_q20_attention_status cr_q20_causal_attention_apply(const int32_t *query, const int32_t *keys, const int32_t *values, uint32_t positions, uint32_t dim, int32_t *scores, int32_t *probabilities, int32_t *output)
{
    uint32_t p, d;
    if (!query || !keys || !values || !scores || !probabilities || !output) return CR_Q20_ATTENTION_INVALID_ARGUMENT;
    if (!positions || positions > MAX_POSITIONS || !dim || dim > MAX_DIM) return CR_Q20_ATTENTION_UNSUPPORTED_DIMENSION;
    for (p = 0; p < positions; p++) { int64_t sum = 0; for (d = 0; d < dim; d++) sum += ((int64_t)query[d] * keys[(size_t)p * dim + d]) / Q20; scores[p] = sat(sum); }
    if (cr_q20_softmax_apply(scores, positions, probabilities) != CR_Q20_SOFTMAX_OK) return CR_Q20_ATTENTION_SOFTMAX_FAILURE;
    for (d = 0; d < dim; d++) { int64_t sum = 0; for (p = 0; p < positions; p++) sum += ((int64_t)probabilities[p] * values[(size_t)p * dim + d]) / Q20; output[d] = sat(sum); }
    return CR_Q20_ATTENTION_OK;
}

cr_q20_attention_status cr_q20_causal_attention_from_cache(const int32_t *query,
    const cr_kv_cache *cache, uint32_t layer, uint32_t positions,
    int32_t *scores, int32_t *probabilities, int32_t *output)
{
    uint32_t p, d;
    if (!query || !cache || !scores || !probabilities || !output) return CR_Q20_ATTENTION_INVALID_ARGUMENT;
    if (layer >= cache->layers || !positions || positions > CR_KV_CACHE_CAPACITY ||
        positions > MAX_POSITIONS || !cache->kv_dim) return CR_Q20_ATTENTION_UNSUPPORTED_DIMENSION;
    for (p = 0; p < positions; p++) {
        const int32_t *key = cr_kv_cache_get(cache, layer, p, 0);
        int64_t sum = 0;
        if (!key) return CR_Q20_ATTENTION_INVALID_ARGUMENT;
        for (d = 0; d < cache->kv_dim; d++) sum += ((int64_t)query[d] * key[d]) / Q20;
        scores[p] = sat(sum);
    }
    if (cr_q20_softmax_apply(scores, positions, probabilities) != CR_Q20_SOFTMAX_OK) return CR_Q20_ATTENTION_SOFTMAX_FAILURE;
    for (d = 0; d < cache->kv_dim; d++) {
        int64_t sum = 0;
        for (p = 0; p < positions; p++) {
            const int32_t *value = cr_kv_cache_get(cache, layer, p, 1);
            if (!value) return CR_Q20_ATTENTION_INVALID_ARGUMENT;
            sum += ((int64_t)probabilities[p] * value[d]) / Q20;
        }
        output[d] = sat(sum);
    }
    return CR_Q20_ATTENTION_OK;
}
