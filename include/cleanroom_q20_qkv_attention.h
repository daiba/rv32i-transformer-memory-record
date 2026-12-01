#ifndef CLEANROOM_Q20_QKV_ATTENTION_H
#define CLEANROOM_Q20_QKV_ATTENTION_H
#include "cleanroom_kv_cache.h"
#include "cleanroom_static_model_view.h"
#include <stdint.h>
typedef enum { CR_Q20_QKV_OK=0, CR_Q20_QKV_INVALID_ARGUMENT, CR_Q20_QKV_INVALID_SHAPE, CR_Q20_QKV_PROJECTION_FAILURE, CR_Q20_QKV_CACHE_FAILURE, CR_Q20_QKV_ATTENTION_FAILURE } cr_q20_qkv_status;
cr_q20_qkv_status cr_q20_qkv_attention_apply(const int32_t *input,const cr_model_projection *q,const cr_model_projection *k,const cr_model_projection *v,cr_kv_cache *cache,uint32_t layer,uint32_t position,int32_t *query,int32_t *key,int32_t *value,int32_t *scores,int32_t *probabilities,int32_t *output);
#endif
