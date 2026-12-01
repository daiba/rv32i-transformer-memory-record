#include "cleanroom_q20_embedding.h"
#include <stdint.h>
#include <stdio.h>
int main(void){static const int32_t data[]={1,2,3,4};cr_model_q20_tensor t={data,2,2,sizeof(data)};int32_t out[]={77,88};if(cr_q20_embedding_lookup(&t,1,out)!=CR_Q20_EMBEDDING_OK||out[0]!=3||out[1]!=4)return 1;if(cr_q20_embedding_lookup(&t,2,out)!=CR_Q20_EMBEDDING_TOKEN_OUT_OF_RANGE||out[0]!=3)return 2;puts("cleanroom_q20_embedding: PASS");return 0;}
