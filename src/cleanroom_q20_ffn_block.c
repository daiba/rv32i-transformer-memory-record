#include "cleanroom_q20_ffn_block.h"
#include <limits.h>
static int32_t sat(long long v){if(v>INT32_MAX)return INT32_MAX;if(v<INT32_MIN)return INT32_MIN;return (int32_t)v;}
cr_q20_ffn_block_status cr_q20_ffn_block_apply(const int32_t *in,const cr_model_q20_tensor *sc,uint32_t d,const cr_model_projection *w1,const cr_model_projection *w3,const cr_model_projection *w2,int32_t *n,int32_t *a,int32_t *b,int32_t *f,int32_t *out){uint32_t i;if(!in||!sc||!d||!w1||!w3||!w2||!n||!a||!b||!f||!out)return CR_Q20_FFN_BLOCK_INVALID;if(cr_q20_rmsnorm_apply(in,sc,d,n)!=CR_Q20_RMSNORM_OK)return CR_Q20_FFN_BLOCK_RMS_FAILURE;if(cr_q20_ffn_apply(n,w1,w3,w2,a,b,f)!=CR_Q20_FFN_OK)return CR_Q20_FFN_BLOCK_FFN_FAILURE;for(i=0;i<d;i++)out[i]=sat((long long)in[i]+f[i]);return CR_Q20_FFN_BLOCK_OK;}
