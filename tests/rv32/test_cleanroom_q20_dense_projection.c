#include "cleanroom_q20_dense_projection.h"

#include <stdint.h>

#define Q20 1048576

int main(void)
{
    static const int32_t weights[] = {
        Q20, Q20, Q20,
        Q20, -Q20, Q20,
    };
    const cr_model_projection projection = {
        weights, 3, 2, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(weights)
    };
    int32_t input[] = { Q20, 2 * Q20, -Q20 };
    int32_t output[] = { 0, 0 };

    if (cr_q20_dense_project(&projection, input, output) != CR_Q20_DENSE_OK) {
        return 1;
    }
    if (output[0] != 2 * Q20 || output[1] != -2 * Q20) {
        return 2;
    }
    return 0;
}
