#include "cleanroom_q20_ffn.h"
#include "cleanroom_q20_silu.h"

#include <stdint.h>
#include <stdio.h>

#define Q20 1048576

static int failures;

static void expect_status(const char *name, cr_q20_ffn_status actual,
                          cr_q20_ffn_status expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %d, expected %d\n", name, (int)actual,
                (int)expected);
        failures++;
    }
}

static void expect_i32(const char *name, int32_t actual, int32_t expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %ld, expected %ld\n", name,
                (long)actual, (long)expected);
        failures++;
    }
}

int main(void)
{
    static const int32_t identity[] = { Q20, 0, 0, Q20 };
    static const int32_t gate[] = { Q20, 0, Q20, 0 };
    cr_model_projection input_projection = {
        identity, 2, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(identity)
    };
    const cr_model_projection gate_projection = {
        gate, 2, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(gate)
    };
    const cr_model_projection output_projection = {
        identity, 2, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(identity)
    };
    const int32_t input[] = { Q20, -Q20 };
    int32_t hidden_activation[2] = { 0, 0 };
    int32_t hidden_gate[2] = { 0, 0 };
    int32_t output[] = { 0, 0 };

    expect_status("ffn", cr_q20_ffn_apply(input, &input_projection,
                                            &gate_projection, &output_projection,
                                            hidden_activation, hidden_gate, output),
                  CR_Q20_FFN_OK);
    expect_i32("ffn output 0", output[0], cr_q20_silu_lut_apply(Q20));
    expect_i32("ffn output 1", output[1], cr_q20_silu_lut_apply(-Q20));

    input_projection.bytes--;
    output[0] = 77;
    output[1] = 88;
    expect_status("invalid projection", cr_q20_ffn_apply(input, &input_projection,
                                                           &gate_projection,
                                                           &output_projection,
                                                           hidden_activation,
                                                           hidden_gate, output),
                  CR_Q20_FFN_PROJECTION_FAILURE);
    expect_i32("invalid preserves output 0", output[0], 77);
    expect_i32("invalid preserves output 1", output[1], 88);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_q20_ffn: PASS");
    return 0;
}
