#include "cleanroom_q20_qkv_attention.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void){static const int32_t w[]={Q20};cr_model_projection p={w,1,1,CR_MODEL_VIEW_DENSE_Q20_V1,sizeof(w)};int32_t mem[32]={0},in[]={Q20},qq[1],kk[1],vv[1],scores[16],prob[16],out[1];cr_kv_cache c;if(cr_kv_cache_init(&c,mem,32,1,1)!=CR_KV_OK)return 1;if(cr_q20_qkv_attention_apply(in,&p,&p,&p,&c,0,0,qq,kk,vv,scores,prob,out)!=CR_Q20_QKV_OK||out[0]!=Q20)return 2;if(cr_q20_qkv_attention_apply(in,&p,&p,&p,&c,0,1,qq,kk,vv,scores,prob,out)!=CR_Q20_QKV_OK||out[0]!=Q20)return 3;puts("cleanroom_q20_qkv_attention: PASS");return 0;}
