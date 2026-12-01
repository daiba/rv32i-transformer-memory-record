#include "cleanroom_q20.h"

#include <limits.h>
#include <stdint.h>

int main(void)
{
    int32_t value = 42;

    if (cr_q20_add(INT32_MAX, 1) != INT32_MAX) {
        return 1;
    }
    if (cr_q20_sub(INT32_MIN, 1) != INT32_MIN) {
        return 2;
    }
    if (cr_q20_neg(INT32_MIN) != INT32_MAX) {
        return 3;
    }
    if (cr_q20_mul(-1, CR_Q20_SCALE) != -1) {
        return 4;
    }
    if (cr_q20_div(-1, CR_Q20_SCALE, &value) != CR_Q20_OK || value != -1) {
        return 5;
    }
    if (cr_q20_div(1, 0, &value) != CR_Q20_DIVIDE_BY_ZERO || value != -1) {
        return 6;
    }
    return 0;
}
