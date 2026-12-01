#include "cleanroom_q20_rotary.h"
#include <limits.h>
#include <stdint.h>
#define Q20 INT64_C(1048576)
static int32_t sat(int64_t v) { if (v > INT32_MAX) return INT32_MAX; if (v < INT32_MIN) return INT32_MIN; return (int32_t)v; }
cr_q20_rotary_status cr_q20_rotary_apply(const int32_t *input, const int32_t *cosine, const int32_t *sine, uint32_t pairs, int32_t *output)
{
 uint32_t i; if (!input || !cosine || !sine || !output || !pairs) return CR_Q20_ROTARY_INVALID_ARGUMENT;
 for (i=0;i<pairs;i++) { int64_t a=input[2*i], b=input[2*i+1], c=cosine[i], s=sine[i]; output[2*i]=sat((a*c)/Q20-(b*s)/Q20); output[2*i+1]=sat((a*s)/Q20+(b*c)/Q20); }
 return CR_Q20_ROTARY_OK;
}
