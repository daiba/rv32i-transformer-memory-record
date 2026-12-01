#include "cleanroom_q20_layer.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void){static const int32_t one[]={Q20};cr_model_q20_tensor sc={one,1,1,sizeof(one)};cr_model_projection p={one,1,1,CR_MODEL_VIEW_DENSE_Q20_V1,sizeof(one)};int32_t mem[32]={0},in[]={Q20},an[1],q[1],k[1],v[1],s[16],pr[16],a[1],aw[1],fn[1],ha[1],hb[1],fw[1],out[1];cr_kv_cache c;if(cr_kv_cache_init(&c,mem,32,1,1)!=CR_KV_OK)return 1;if(cr_q20_layer_apply(in,1,&sc,&p,&p,&p,&p,&c,0,0,&sc,&p,&p,&p,an,q,k,v,s,pr,a,aw,fn,ha,hb,fw,out)!=CR_Q20_LAYER_OK||out[0]<=Q20)return 2;puts("cleanroom_q20_layer: PASS");return 0;}
