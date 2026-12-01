#ifndef CLEANROOM_KV_CACHE_H
#define CLEANROOM_KV_CACHE_H
#include <stddef.h>
#include <stdint.h>
#define CR_KV_CACHE_CAPACITY 16u
typedef enum { CR_KV_OK=0, CR_KV_INVALID_ARGUMENT, CR_KV_OUT_OF_RANGE } cr_kv_status;
typedef struct { int32_t *words; size_t word_count; uint32_t layers; uint32_t kv_dim; } cr_kv_cache;
cr_kv_status cr_kv_cache_init(cr_kv_cache *cache, int32_t *words, size_t word_count, uint32_t layers, uint32_t kv_dim);
void cr_kv_cache_reset(cr_kv_cache *cache);
cr_kv_status cr_kv_cache_append(cr_kv_cache *cache, uint32_t layer, uint32_t position, const int32_t *key, const int32_t *value);
cr_kv_status cr_kv_cache_clear_entry(cr_kv_cache *cache, uint32_t layer, uint32_t position);
const int32_t *cr_kv_cache_get(const cr_kv_cache *cache, uint32_t layer, uint32_t position, uint32_t value_kind);
#endif
