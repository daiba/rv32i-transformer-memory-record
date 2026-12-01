#ifndef CLEANROOM_Q20_CAUSAL_ATTENTION_H
#define CLEANROOM_Q20_CAUSAL_ATTENTION_H
#include <stdint.h>
typedef enum { CR_Q20_ATTENTION_OK = 0, CR_Q20_ATTENTION_INVALID_ARGUMENT, CR_Q20_ATTENTION_UNSUPPORTED_DIMENSION, CR_Q20_ATTENTION_SOFTMAX_FAILURE } cr_q20_attention_status;
cr_q20_attention_status cr_q20_causal_attention_apply(const int32_t *query, const int32_t *keys, const int32_t *values, uint32_t positions, uint32_t dim, int32_t *scores, int32_t *probabilities, int32_t *output);
#endif
