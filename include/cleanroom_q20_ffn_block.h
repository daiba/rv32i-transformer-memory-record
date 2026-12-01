#ifndef CLEANROOM_Q20_FFN_BLOCK_H
#define CLEANROOM_Q20_FFN_BLOCK_H
#include "cleanroom_q20_ffn.h"
#include "cleanroom_q20_rmsnorm.h"
typedef enum { CR_Q20_FFN_BLOCK_OK=0, CR_Q20_FFN_BLOCK_INVALID, CR_Q20_FFN_BLOCK_RMS_FAILURE, CR_Q20_FFN_BLOCK_FFN_FAILURE } cr_q20_ffn_block_status;
cr_q20_ffn_block_status cr_q20_ffn_block_apply(const int32_t *input,const cr_model_q20_tensor *scale,uint32_t dim,const cr_model_projection *w1,const cr_model_projection *w3,const cr_model_projection *w2,int32_t *normalized,int32_t *hidden_a,int32_t *hidden_b,int32_t *ffn_output,int32_t *output);
#endif
