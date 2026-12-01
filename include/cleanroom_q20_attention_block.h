#ifndef CLEANROOM_Q20_ATTENTION_BLOCK_H
#define CLEANROOM_Q20_ATTENTION_BLOCK_H
#include "cleanroom_q20_causal_attention.h"
#include "cleanroom_q20_qkv_attention.h"
#include "cleanroom_q20_residual.h"
cr_q20_attention_status cr_q20_attention_block_apply(const int32_t *input,const cr_model_projection *q,const cr_model_projection *k,const cr_model_projection *v,const cr_model_projection *out_proj,cr_kv_cache *cache,uint32_t layer,uint32_t position,int32_t *query,int32_t *key,int32_t *value,int32_t *scores,int32_t *probabilities,int32_t *attention,int32_t *projection_workspace,int32_t *output);
#endif
