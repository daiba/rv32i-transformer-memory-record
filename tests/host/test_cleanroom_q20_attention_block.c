#include "cleanroom_q20_attention_block.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void){static const int32_t one[]={Q20};cr_model_projection p={one,1,1,CR_MODEL_VIEW_DENSE_Q20_V1,sizeof(one)};int32_t mem[32]={0},in[]={Q20},q[1],k[1],v[1],s[16],pr[16],a[1],w[1],out[1];cr_kv_cache c;if(cr_kv_cache_init(&c,mem,32,1,1)!=CR_KV_OK)return 1;if(cr_q20_attention_block_apply(in,&p,&p,&p,&p,&c,0,0,q,k,v,s,pr,a,w,out)!=CR_Q20_ATTENTION_OK||out[0]!=2*Q20)return 2;puts("cleanroom_q20_attention_block: PASS");return 0;}
