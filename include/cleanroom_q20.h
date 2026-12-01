#ifndef CLEANROOM_Q20_H
#define CLEANROOM_Q20_H

#include <stdint.h>

#define CR_Q20_SCALE ((int32_t)1048576)

typedef enum {
    CR_Q20_OK = 0,
    CR_Q20_INVALID_ARGUMENT,
    CR_Q20_DIVIDE_BY_ZERO,
} cr_q20_status;

int32_t cr_q20_add(int32_t a, int32_t b);
int32_t cr_q20_sub(int32_t a, int32_t b);
int32_t cr_q20_neg(int32_t a);
int32_t cr_q20_mul(int32_t a, int32_t b);
cr_q20_status cr_q20_div(int32_t a, int32_t b, int32_t *out);

#endif /* CLEANROOM_Q20_H */
