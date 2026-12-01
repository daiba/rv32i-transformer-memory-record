#include "cleanroom_q20_softmax.h"
#include "softmax_exp_lut_q20.h"
#include <stdint.h>
#define CR_Q20_SOFTMAX_MAX_LENGTH 4096u
#define CR_Q20_SOFTMAX_STEP (SOFTMAX_EXP_LUT_Q20_SCALE / SOFTMAX_EXP_LUT_Q20_SAMPLE_DENOMINATOR)
#define CR_Q20_SOFTMAX_LIMIT (INT32_C(8) * SOFTMAX_EXP_LUT_Q20_SCALE)

cr_q20_softmax_status cr_q20_softmax_apply(const int32_t *logits, uint32_t length, int32_t *output)
{
    uint32_t i;
    int32_t maximum;
    int64_t sum = 0;
    if (logits == 0 || output == 0) return CR_Q20_SOFTMAX_INVALID_ARGUMENT;
    if (length == 0 || length > CR_Q20_SOFTMAX_MAX_LENGTH) return CR_Q20_SOFTMAX_UNSUPPORTED_DIMENSION;
    maximum = logits[0];
    for (i = 1; i < length; i++) if (logits[i] > maximum) maximum = logits[i];
    for (i = 0; i < length; i++) {
        int64_t delta = (int64_t)logits[i] - maximum;
        int32_t n;
        if (delta < -CR_Q20_SOFTMAX_LIMIT) delta = -CR_Q20_SOFTMAX_LIMIT;
        n = (int32_t)(delta / CR_Q20_SOFTMAX_STEP);
        sum += softmax_exp_lut_q20[n - SOFTMAX_EXP_LUT_Q20_MIN_NUMERATOR];
    }
    for (i = 0; i < length; i++) {
        int64_t delta = (int64_t)logits[i] - maximum;
        int32_t n;
        int32_t e;
        if (delta < -CR_Q20_SOFTMAX_LIMIT) delta = -CR_Q20_SOFTMAX_LIMIT;
        n = (int32_t)(delta / CR_Q20_SOFTMAX_STEP);
        e = softmax_exp_lut_q20[n - SOFTMAX_EXP_LUT_Q20_MIN_NUMERATOR];
        output[i] = (int32_t)(((int64_t)e * SOFTMAX_EXP_LUT_Q20_SCALE) / sum);
    }
    return CR_Q20_SOFTMAX_OK;
}
