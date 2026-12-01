#include "cleanroom_q20.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

static int failures;

static void expect_i32(const char *name, int32_t actual, int32_t expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %ld, expected %ld\n", name,
                (long)actual, (long)expected);
        failures++;
    }
}

static void expect_status(const char *name, cr_q20_status actual,
                          cr_q20_status expected)
{
    if (actual != expected) {
        fprintf(stderr, "%s: got %d, expected %d\n", name,
                (int)actual, (int)expected);
        failures++;
    }
}

int main(void)
{
    int32_t value = 123;

    expect_i32("add saturation", cr_q20_add(INT32_MAX, 1), INT32_MAX);
    expect_i32("sub saturation", cr_q20_sub(INT32_MIN, 1), INT32_MIN);
    expect_i32("neg saturation", cr_q20_neg(INT32_MIN), INT32_MAX);
    expect_i32("mul sub-unit", cr_q20_mul(1, 1), 0);
    expect_i32("mul positive", cr_q20_mul(1, CR_Q20_SCALE), 1);
    expect_i32("mul negative", cr_q20_mul(-1, CR_Q20_SCALE), -1);
    expect_i32("mul saturation", cr_q20_mul(INT32_MAX, INT32_MAX), INT32_MAX);

    expect_status("div positive", cr_q20_div(1, CR_Q20_SCALE, &value),
                  CR_Q20_OK);
    expect_i32("div positive result", value, 1);
    expect_status("div negative", cr_q20_div(-1, CR_Q20_SCALE, &value),
                  CR_Q20_OK);
    expect_i32("div negative result", value, -1);
    expect_status("div zero", cr_q20_div(1, 0, &value), CR_Q20_DIVIDE_BY_ZERO);
    expect_i32("div zero preserves output", value, -1);
    expect_status("div null output", cr_q20_div(1, 1, 0),
                  CR_Q20_INVALID_ARGUMENT);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_q20: PASS");
    return 0;
}
