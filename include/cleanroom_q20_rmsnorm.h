#ifndef CLEANROOM_Q20_RMSNORM_H
#define CLEANROOM_Q20_RMSNORM_H

#include "cleanroom_static_model_view.h"

#include <stdint.h>

typedef enum {
    CR_Q20_RMSNORM_OK = 0,
    CR_Q20_RMSNORM_INVALID_ARGUMENT,
    CR_Q20_RMSNORM_INVALID_SCALE,
    CR_Q20_RMSNORM_UNSUPPORTED_DIMENSION,
    CR_Q20_RMSNORM_VALUE_OUT_OF_RANGE,
} cr_q20_rmsnorm_status;

cr_q20_rmsnorm_status cr_q20_rmsnorm_apply(
    const int32_t *input,
    const cr_model_q20_tensor *scale,
    uint32_t length,
    int32_t *output);

#endif /* CLEANROOM_Q20_RMSNORM_H */
