#include "cleanroom_q20_softmax.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void)
{
    int32_t equal[] = { 0, 0 };
    int32_t out[] = { 77, 88 };
    int32_t peaked[] = { 0, -8 * Q20 };
    if (cr_q20_softmax_apply(equal, 2, out) != CR_Q20_SOFTMAX_OK ||
        out[0] != Q20 / 2 || out[1] != Q20 / 2) return 1;
    if (cr_q20_softmax_apply(peaked, 2, out) != CR_Q20_SOFTMAX_OK ||
        out[0] <= out[1] || out[0] <= 0 || out[1] <= 0) return 2;
    out[0] = 77; out[1] = 88;
    if (cr_q20_softmax_apply(equal, 0, out) != CR_Q20_SOFTMAX_UNSUPPORTED_DIMENSION || out[0] != 77 || out[1] != 88) return 3;
    puts("cleanroom_q20_softmax: PASS");
    return 0;
}
