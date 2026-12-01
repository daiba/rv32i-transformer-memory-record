#include "cleanroom_q20.h"

#include <limits.h>
#include <stdint.h>

static int32_t saturate_i64(int64_t value)
{
    if (value > INT32_MAX) {
        return INT32_MAX;
    }
    if (value < INT32_MIN) {
        return INT32_MIN;
    }
    return (int32_t)value;
}

int32_t cr_q20_add(int32_t a, int32_t b)
{
    return saturate_i64((int64_t)a + b);
}

int32_t cr_q20_sub(int32_t a, int32_t b)
{
    return saturate_i64((int64_t)a - b);
}

int32_t cr_q20_neg(int32_t a)
{
    if (a == INT32_MIN) {
        return INT32_MAX;
    }
    return -a;
}

int32_t cr_q20_mul(int32_t a, int32_t b)
{
    return saturate_i64(((int64_t)a * b) / CR_Q20_SCALE);
}

cr_q20_status cr_q20_div(int32_t a, int32_t b, int32_t *out)
{
    if (out == 0) {
        return CR_Q20_INVALID_ARGUMENT;
    }
    if (b == 0) {
        return CR_Q20_DIVIDE_BY_ZERO;
    }

    *out = saturate_i64(((int64_t)a * CR_Q20_SCALE) / b);
    return CR_Q20_OK;
}
