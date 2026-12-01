#ifndef CLEANROOM_Q20_ROTARY_H
#define CLEANROOM_Q20_ROTARY_H
#include <stdint.h>
typedef enum { CR_Q20_ROTARY_OK = 0, CR_Q20_ROTARY_INVALID_ARGUMENT } cr_q20_rotary_status;
cr_q20_rotary_status cr_q20_rotary_apply(const int32_t *input, const int32_t *cosine, const int32_t *sine, uint32_t pairs, int32_t *output);
#endif
