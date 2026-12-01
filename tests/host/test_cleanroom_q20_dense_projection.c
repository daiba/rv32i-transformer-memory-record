#include "cleanroom_q20_dense_projection.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define Q20 1048576

static int failures;

static void expect_status(const char *name, cr_q20_dense_status actual,
                          cr_q20_dense_status expected)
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
    static const int32_t weights[] = {
        Q20, Q20, Q20,
        Q20, -Q20, Q20,
    };
    static const int32_t saturating_weight[] = { INT32_MAX };
    const cr_model_projection projection = {
        weights, 3, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(weights)
    };
    const cr_model_projection saturating_projection = {
        saturating_weight, 1, 1, CR_MODEL_VIEW_DENSE_Q20_V1,
        sizeof(saturating_weight)
    };
    int32_t input[] = { Q20, 2 * Q20, -Q20 };
    int32_t output[] = { 77, 88 };
    int32_t saturating_input[] = { INT32_MAX };
    int32_t saturating_output[] = { 0 };
    cr_model_projection invalid_projection = projection;

    expect_status("projection", cr_q20_dense_project(&projection, input, output),
                  CR_Q20_DENSE_OK);
    expect_i32("projection output 0", output[0], 2 * Q20);
    expect_i32("projection output 1", output[1], -2 * Q20);

    expect_status("saturating projection",
                  cr_q20_dense_project(&saturating_projection, saturating_input,
                                       saturating_output),
                  CR_Q20_DENSE_OK);
    expect_i32("saturating output", saturating_output[0], INT32_MAX);

    invalid_projection.bytes--;
    output[0] = 77;
    output[1] = 88;
    expect_status("invalid bytes",
                  cr_q20_dense_project(&invalid_projection, input, output),
                  CR_Q20_DENSE_INVALID_PROJECTION);
    expect_i32("invalid preserves output 0", output[0], 77);
    expect_i32("invalid preserves output 1", output[1], 88);

    invalid_projection = projection;
    invalid_projection.encoding_profile = 2;
    expect_status("unsupported profile",
                  cr_q20_dense_project(&invalid_projection, input, output),
                  CR_Q20_DENSE_UNSUPPORTED_PROFILE);

    expect_status("null output", cr_q20_dense_project(&projection, input, 0),
                  CR_Q20_DENSE_INVALID_ARGUMENT);

    if (failures != 0) {
        return 1;
    }
    puts("cleanroom_q20_dense_projection: PASS");
    return 0;
}
