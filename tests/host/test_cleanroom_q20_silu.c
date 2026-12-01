#include "cleanroom_q20_silu.h"

#include "silu_lut_q20.h"

#include <stdint.h>
#include <stdio.h>

#define Q20 1048576

static int failures;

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
    expect_i32("zero", cr_q20_silu_lut_apply(0), silu_lut_q20[2048]);
    expect_i32("negative endpoint", cr_q20_silu_lut_apply(-8 * Q20),
               silu_lut_q20[0]);
    expect_i32("positive endpoint", cr_q20_silu_lut_apply(8 * Q20),
               silu_lut_q20[4096]);
    expect_i32("negative clamp", cr_q20_silu_lut_apply(INT32_MIN),
               silu_lut_q20[0]);
    expect_i32("positive clamp", cr_q20_silu_lut_apply(INT32_MAX),
               silu_lut_q20[4096]);
    expect_i32("toward zero negative grid", cr_q20_silu_lut_apply(-1),
               silu_lut_q20[2048]);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_q20_silu: PASS");
    return 0;
}
