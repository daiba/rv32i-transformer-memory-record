#include "cleanroom_q20_rotary.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void) { int32_t x[]={Q20,0}, c[]={0}, s[]={Q20}, y[]={77,88}; if(cr_q20_rotary_apply(x,c,s,1,y)!=CR_Q20_ROTARY_OK||y[0]!=0||y[1]!=Q20)return 1; y[0]=77; if(cr_q20_rotary_apply(x,c,s,0,y)!=CR_Q20_ROTARY_INVALID_ARGUMENT||y[0]!=77)return 2; puts("cleanroom_q20_rotary: PASS"); return 0; }
