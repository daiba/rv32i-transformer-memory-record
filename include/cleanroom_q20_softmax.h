#ifndef CLEANROOM_Q20_SOFTMAX_H
#define CLEANROOM_Q20_SOFTMAX_H
#include <stdint.h>
typedef enum { CR_Q20_SOFTMAX_OK = 0, CR_Q20_SOFTMAX_INVALID_ARGUMENT, CR_Q20_SOFTMAX_UNSUPPORTED_DIMENSION } cr_q20_softmax_status;
cr_q20_softmax_status cr_q20_softmax_apply(const int32_t *logits, uint32_t length, int32_t *output);
#endif
