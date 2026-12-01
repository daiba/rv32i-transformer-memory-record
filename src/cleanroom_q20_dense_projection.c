#include "cleanroom_q20_dense_projection.h"

#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CR_Q20_DENSE_MAX_INPUT_DIM 4096u
#define CR_Q20_SCALE_I64 INT64_C(1048576)

static int multiply_size(size_t a, size_t b, size_t *out)
{
    if (a != 0 && b > SIZE_MAX / a) {
        return 0;
    }
    *out = a * b;
    return 1;
}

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

static cr_q20_dense_status validate(const cr_model_projection *projection,
                                    const int32_t *input, int32_t *output)
{
    size_t elements;
    size_t bytes;

    if (projection == 0 || !valid_q20_pointer(input) ||
        !valid_q20_pointer(output)) {
        return CR_Q20_DENSE_INVALID_ARGUMENT;
    }
    if (projection->encoding_profile != CR_MODEL_VIEW_DENSE_Q20_V1) {
        return CR_Q20_DENSE_UNSUPPORTED_PROFILE;
    }
    if (!valid_q20_pointer(projection->data) || projection->input_dim == 0 ||
        projection->output_dim == 0) {
        return CR_Q20_DENSE_INVALID_PROJECTION;
    }
    if (projection->input_dim > CR_Q20_DENSE_MAX_INPUT_DIM) {
        return CR_Q20_DENSE_UNSUPPORTED_DIMENSION;
    }
    if (!multiply_size(projection->input_dim, projection->output_dim,
                       &elements) ||
        !multiply_size(elements, sizeof(int32_t), &bytes) ||
        projection->bytes != bytes) {
        return CR_Q20_DENSE_INVALID_PROJECTION;
    }
    return CR_Q20_DENSE_OK;
}

cr_q20_dense_status cr_q20_dense_project(
    const cr_model_projection *projection,
    const int32_t *input,
    int32_t *output)
{
    const int32_t *weights;
    uint32_t output_index;
    cr_q20_dense_status status = validate(projection, input, output);

    if (status != CR_Q20_DENSE_OK) {
        return status;
    }

    weights = projection->data;
    for (output_index = 0; output_index < projection->output_dim;
         output_index++) {
        uint32_t input_index;
        int64_t accumulator = 0;
        const int32_t *row = weights +
                             (size_t)output_index * projection->input_dim;

        for (input_index = 0; input_index < projection->input_dim;
             input_index++) {
            accumulator += ((int64_t)row[input_index] * input[input_index]) /
                           CR_Q20_SCALE_I64;
        }
        output[output_index] = saturate_i64(accumulator);
    }
    return CR_Q20_DENSE_OK;
}
