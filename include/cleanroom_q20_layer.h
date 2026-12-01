#ifndef CLEANROOM_Q20_LAYER_H
#define CLEANROOM_Q20_LAYER_H
#include "cleanroom_q20_attention_block.h"
#include "cleanroom_q20_ffn_block.h"
typedef enum { CR_Q20_LAYER_OK=0, CR_Q20_LAYER_INVALID, CR_Q20_LAYER_ATTENTION_FAILURE, CR_Q20_LAYER_FFN_FAILURE } cr_q20_layer_status;
cr_q20_layer_status cr_q20_layer_apply(const int32_t *input,uint32_t dim,const cr_model_q20_tensor *attention_scale,const cr_model_projection *q,const cr_model_projection *k,const cr_model_projection *v,const cr_model_projection *attention_out,cr_kv_cache *cache,uint32_t layer,uint32_t position,const cr_model_q20_tensor *ffn_scale,const cr_model_projection *w1,const cr_model_projection *w3,const cr_model_projection *w2,int32_t *attention_norm,int32_t *query,int32_t *key,int32_t *value,int32_t *scores,int32_t *probabilities,int32_t *attention,int32_t *attention_workspace,int32_t *ffn_norm,int32_t *hidden_a,int32_t *hidden_b,int32_t *ffn_workspace,int32_t *output);
#endif
