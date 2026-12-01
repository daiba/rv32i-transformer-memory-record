#include "cleanroom_q20_residual.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void){static const int32_t w[]={Q20,0,0,Q20};cr_model_projection p={w,2,2,CR_MODEL_VIEW_DENSE_Q20_V1,sizeof(w)};int32_t r[]={Q20,-Q20},in[]={2*Q20,Q20},work[2],out[2];if(cr_q20_project_add(r,in,&p,work,out)!=CR_Q20_RESIDUAL_OK||out[0]!=3*Q20||out[1]!=0)return 1;puts("cleanroom_q20_residual: PASS");return 0;}
