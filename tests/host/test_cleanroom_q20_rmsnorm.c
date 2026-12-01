#include "cleanroom_q20_rmsnorm.h"

#include <stdint.h>
#include <stdio.h>

#define Q20 1048576

static int failures;

static void expect_status(const char *name, cr_q20_rmsnorm_status actual,
                          cr_q20_rmsnorm_status expected)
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
    int32_t input[] = { Q20, -Q20 };
    int32_t scale_values[] = { Q20, Q20 };
    cr_model_q20_tensor scale = {
        scale_values, 2, 1, sizeof(scale_values)
    };
    int32_t output[] = { 77, 88 };

    expect_status("unit vector", cr_q20_rmsnorm_apply(input, &scale, 2, output),
                  CR_Q20_RMSNORM_OK);
    expect_i32("unit vector output 0", output[0], Q20);
    expect_i32("unit vector output 1", output[1], -Q20);

    input[0] = 0;
    input[1] = 0;
    expect_status("zero vector", cr_q20_rmsnorm_apply(input, &scale, 2, output),
                  CR_Q20_RMSNORM_OK);
    expect_i32("zero vector output 0", output[0], 0);
    expect_i32("zero vector output 1", output[1], 0);

    input[0] = (1 << 24) + 1;
    output[0] = 77;
    output[1] = 88;
    expect_status("out of range", cr_q20_rmsnorm_apply(input, &scale, 2, output),
                  CR_Q20_RMSNORM_VALUE_OUT_OF_RANGE);
    expect_i32("out of range preserves output 0", output[0], 77);
    expect_i32("out of range preserves output 1", output[1], 88);

    input[0] = Q20;
    scale.bytes--;
    expect_status("invalid scale", cr_q20_rmsnorm_apply(input, &scale, 2, output),
                  CR_Q20_RMSNORM_INVALID_SCALE);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_q20_rmsnorm: PASS");
    return 0;
}
