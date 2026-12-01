#include "cleanroom_q20_ffn_block.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void){static const int32_t one[]={Q20};cr_model_q20_tensor sc={one,1,1,sizeof(one)};cr_model_projection p={one,1,1,CR_MODEL_VIEW_DENSE_Q20_V1,sizeof(one)};int32_t in[]={Q20},n[1],a[1],b[1],f[1],out[1];if(cr_q20_ffn_block_apply(in,&sc,1,&p,&p,&p,n,a,b,f,out)!=CR_Q20_FFN_BLOCK_OK||out[0]<=Q20)return 1;puts("cleanroom_q20_ffn_block: PASS");return 0;}
