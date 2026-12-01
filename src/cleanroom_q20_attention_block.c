#include "cleanroom_q20_attention_block.h"
cr_q20_attention_status cr_q20_attention_block_apply(const int32_t *in,const cr_model_projection *q,const cr_model_projection *k,const cr_model_projection *v,const cr_model_projection *o,cr_kv_cache *c,uint32_t l,uint32_t p,int32_t *qq,int32_t *kk,int32_t *vv,int32_t *s,int32_t *pr,int32_t *a,int32_t *w,int32_t *out){
 if(cr_q20_qkv_attention_apply(in,q,k,v,c,l,p,qq,kk,vv,s,pr,a)!=CR_Q20_QKV_OK)return CR_Q20_ATTENTION_INVALID_ARGUMENT;
 if(cr_q20_project_add(in,a,o,w,out)!=CR_Q20_RESIDUAL_OK){(void)cr_kv_cache_clear_entry(c,l,p);return CR_Q20_ATTENTION_SOFTMAX_FAILURE;}
 return CR_Q20_ATTENTION_OK;
}
