#include "cleanroom_q20_silu.h"

#include "silu_lut_q20.h"

#include <stdint.h>

#define CR_Q20_SILU_DOMAIN_LIMIT (INT32_C(8) * SILU_LUT_Q20_SCALE)
#define CR_Q20_SILU_STEP_Q20 (SILU_LUT_Q20_SCALE / SILU_LUT_Q20_SAMPLE_DENOMINATOR)

int32_t cr_q20_silu_lut_apply(int32_t input)
{
    int32_t sample_numerator;

    if (input < -CR_Q20_SILU_DOMAIN_LIMIT) {
        input = -CR_Q20_SILU_DOMAIN_LIMIT;
    } else if (input > CR_Q20_SILU_DOMAIN_LIMIT) {
        input = CR_Q20_SILU_DOMAIN_LIMIT;
    }
    sample_numerator = input / CR_Q20_SILU_STEP_Q20;
    return silu_lut_q20[sample_numerator - SILU_LUT_Q20_MIN_NUMERATOR];
}
