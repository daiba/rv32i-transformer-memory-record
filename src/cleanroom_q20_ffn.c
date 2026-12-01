#include "cleanroom_q20_ffn.h"

#include "cleanroom_q20_dense_projection.h"
#include "cleanroom_q20_silu.h"

#include <limits.h>
#include <stdint.h>

#define CR_Q20_SCALE_I64 INT64_C(1048576)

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

static int compatible_shapes(const cr_model_projection *input_projection,
                             const cr_model_projection *gate_projection,
                             const cr_model_projection *output_projection)
{
    return input_projection->input_dim == gate_projection->input_dim &&
           input_projection->output_dim == gate_projection->output_dim &&
           output_projection->input_dim == input_projection->output_dim &&
           output_projection->output_dim == input_projection->input_dim;
}

cr_q20_ffn_status cr_q20_ffn_apply(
    const int32_t *input,
    const cr_model_projection *input_projection,
    const cr_model_projection *gate_projection,
    const cr_model_projection *output_projection,
    int32_t *hidden_activation,
    int32_t *hidden_gate,
    int32_t *output)
{
    uint32_t index;
    cr_q20_dense_status projection_status;

    if (!valid_q20_pointer(input) || input_projection == 0 ||
        gate_projection == 0 || output_projection == 0 ||
        !valid_q20_pointer(hidden_activation) || !valid_q20_pointer(hidden_gate) ||
        !valid_q20_pointer(output)) {
        return CR_Q20_FFN_INVALID_ARGUMENT;
    }
    if (!compatible_shapes(input_projection, gate_projection, output_projection)) {
        return CR_Q20_FFN_INVALID_SHAPE;
    }

    projection_status = cr_q20_dense_project(input_projection, input,
                                              hidden_activation);
    if (projection_status != CR_Q20_DENSE_OK) {
        return CR_Q20_FFN_PROJECTION_FAILURE;
    }
    projection_status = cr_q20_dense_project(gate_projection, input, hidden_gate);
    if (projection_status != CR_Q20_DENSE_OK) {
        return CR_Q20_FFN_PROJECTION_FAILURE;
    }
    for (index = 0; index < input_projection->output_dim; index++) {
        int64_t activated = cr_q20_silu_lut_apply(hidden_activation[index]);

        hidden_activation[index] = saturate_i64(
            (activated * hidden_gate[index]) / CR_Q20_SCALE_I64);
    }
    projection_status = cr_q20_dense_project(output_projection, hidden_activation,
                                              output);
    if (projection_status != CR_Q20_DENSE_OK) {
        return CR_Q20_FFN_PROJECTION_FAILURE;
    }
    return CR_Q20_FFN_OK;
}
