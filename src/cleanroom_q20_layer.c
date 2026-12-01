#include "cleanroom_q20_layer.h"
cr_q20_layer_status cr_q20_layer_apply(const int32_t *in,uint32_t d,const cr_model_q20_tensor *as,const cr_model_projection *q,const cr_model_projection *k,const cr_model_projection *v,const cr_model_projection *ao,cr_kv_cache *c,uint32_t l,uint32_t p,const cr_model_q20_tensor *fs,const cr_model_projection *w1,const cr_model_projection *w3,const cr_model_projection *w2,int32_t *an,int32_t *qq,int32_t *kk,int32_t *vv,int32_t *s,int32_t *pr,int32_t *a,int32_t *aw,int32_t *fn,int32_t *ha,int32_t *hb,int32_t *fw,int32_t *out){
 if(!in||!d||!as||!fs||!out)return CR_Q20_LAYER_INVALID;
 if(cr_q20_rmsnorm_apply(in,as,d,an)!=CR_Q20_RMSNORM_OK)return CR_Q20_LAYER_ATTENTION_FAILURE;
 if(cr_q20_attention_block_apply(in,q,k,v,ao,c,l,p,qq,kk,vv,s,pr,a,aw,fn)!=CR_Q20_ATTENTION_OK)return CR_Q20_LAYER_ATTENTION_FAILURE;
 if(cr_q20_ffn_block_apply(fn,fs,d,w1,w3,w2,an,ha,hb,fw,out)!=CR_Q20_FFN_BLOCK_OK){(void)cr_kv_cache_clear_entry(c,l,p);return CR_Q20_LAYER_FFN_FAILURE;}
 return CR_Q20_LAYER_OK;
}
