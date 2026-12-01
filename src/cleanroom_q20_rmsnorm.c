#include "cleanroom_q20_rmsnorm.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CR_Q20_RMSNORM_MAX_LENGTH 4096u
#define CR_Q20_RMSNORM_MAX_ABS (INT32_C(1) << 24)
#define CR_Q20_SCALE_I64 INT64_C(1048576)
#define CR_Q20_SQUARED_SCALE (INT64_C(1) << 40)

static int valid_q20_pointer(const void *pointer)
{
    return pointer != 0 && ((uintptr_t)pointer % _Alignof(int32_t)) == 0;
}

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

static uint64_t floor_sqrt_u64(uint64_t value)
{
    uint64_t result = 0;
    uint64_t bit = UINT64_C(1) << 62;

    while (bit > value) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (value >= result + bit) {
            value -= result + bit;
            result = (result >> 1) + bit;
        } else {
            result >>= 1;
        }
        bit >>= 2;
    }
    return result;
}

static cr_q20_rmsnorm_status validate(const int32_t *input,
                                      const cr_model_q20_tensor *scale,
                                      uint32_t length, int32_t *output)
{
    uint32_t index;
    size_t expected_bytes;

    if (!valid_q20_pointer(input) || !valid_q20_pointer(output) || scale == 0) {
        return CR_Q20_RMSNORM_INVALID_ARGUMENT;
    }
    if (length == 0 || length > CR_Q20_RMSNORM_MAX_LENGTH) {
        return CR_Q20_RMSNORM_UNSUPPORTED_DIMENSION;
    }
    expected_bytes = (size_t)length * sizeof(int32_t);
    if (!valid_q20_pointer(scale->data) || scale->rows != length ||
        scale->columns != 1 || scale->bytes != expected_bytes) {
        return CR_Q20_RMSNORM_INVALID_SCALE;
    }
    for (index = 0; index < length; index++) {
        if (input[index] > CR_Q20_RMSNORM_MAX_ABS ||
            input[index] < -CR_Q20_RMSNORM_MAX_ABS ||
            scale->data[index] > CR_Q20_RMSNORM_MAX_ABS ||
            scale->data[index] < -CR_Q20_RMSNORM_MAX_ABS) {
            return CR_Q20_RMSNORM_VALUE_OUT_OF_RANGE;
        }
    }
    return CR_Q20_RMSNORM_OK;
}

cr_q20_rmsnorm_status cr_q20_rmsnorm_apply(
    const int32_t *input,
    const cr_model_q20_tensor *scale,
    uint32_t length,
    int32_t *output)
{
    uint32_t index;
    int64_t sum = 0;
    uint64_t root;
    int64_t inverse;
    cr_q20_rmsnorm_status status = validate(input, scale, length, output);

    if (status != CR_Q20_RMSNORM_OK) {
        return status;
    }
    for (index = 0; index < length; index++) {
        sum += (int64_t)input[index] * input[index];
    }
    root = floor_sqrt_u64((uint64_t)(sum / length) + 1u);
    inverse = CR_Q20_SQUARED_SCALE / (int64_t)root;
    for (index = 0; index < length; index++) {
        int64_t normalized = ((int64_t)input[index] * inverse) / CR_Q20_SCALE_I64;
        int64_t scaled = (normalized * scale->data[index]) / CR_Q20_SCALE_I64;

        output[index] = saturate_i64(scaled);
    }
    return CR_Q20_RMSNORM_OK;
}
