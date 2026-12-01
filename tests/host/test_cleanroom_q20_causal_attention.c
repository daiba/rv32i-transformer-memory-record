#include "cleanroom_q20_causal_attention.h"
#include <stdint.h>
#include <stdio.h>
#define Q20 1048576
int main(void) {
    int32_t query[] = { Q20 };
    int32_t keys[] = { 0, Q20 };
    int32_t values[] = { Q20, 3 * Q20 };
    int32_t scores[2], probabilities[2], output[] = { 77 };
    if (cr_q20_causal_attention_apply(query, keys, values, 2, 1, scores, probabilities, output) != CR_Q20_ATTENTION_OK) return 1;
    if (scores[1] <= scores[0] || probabilities[1] <= probabilities[0]) return 2;
    if (output[0] <= 2 * Q20 || output[0] >= 3 * Q20) return 3;
    output[0] = 77;
    if (cr_q20_causal_attention_apply(query, keys, values, 0, 1, scores, probabilities, output) != CR_Q20_ATTENTION_UNSUPPORTED_DIMENSION || output[0] != 77) return 4;
    puts("cleanroom_q20_causal_attention: PASS"); return 0;
}
