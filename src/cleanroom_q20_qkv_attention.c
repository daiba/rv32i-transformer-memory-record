#include "cleanroom_q20_qkv_attention.h"
#include "cleanroom_q20_dense_projection.h"
#include "cleanroom_q20_causal_attention.h"
static int shape(const cr_model_projection *p,const cr_kv_cache *c){return p&&p->input_dim&&p->output_dim==c->kv_dim;}
cr_q20_qkv_status cr_q20_qkv_attention_apply(const int32_t *input,const cr_model_projection *q,const cr_model_projection *k,const cr_model_projection *v,cr_kv_cache *c,uint32_t l,uint32_t p,int32_t *query,int32_t *key,int32_t *value,int32_t *scores,int32_t *probabilities,int32_t *output){
 if(!input||!c||!query||!key||!value||!scores||!probabilities||!output)return CR_Q20_QKV_INVALID_ARGUMENT;
 if(l>=c->layers||p>=CR_KV_CACHE_CAPACITY||!shape(q,c)||!shape(k,c)||!shape(v,c)||q->input_dim!=k->input_dim||q->input_dim!=v->input_dim)return CR_Q20_QKV_INVALID_SHAPE;
 if(cr_q20_dense_project(q,input,query)!=CR_Q20_DENSE_OK||cr_q20_dense_project(k,input,key)!=CR_Q20_DENSE_OK||cr_q20_dense_project(v,input,value)!=CR_Q20_DENSE_OK)return CR_Q20_QKV_PROJECTION_FAILURE;
 if(cr_kv_cache_append(c,l,p,key,value)!=CR_KV_OK)return CR_Q20_QKV_CACHE_FAILURE;
 if(cr_q20_causal_attention_from_cache(query,c,l,p+1,scores,probabilities,output)!=CR_Q20_ATTENTION_OK){(void)cr_kv_cache_clear_entry(c,l,p);return CR_Q20_QKV_ATTENTION_FAILURE;}
 return CR_Q20_QKV_OK;
}
