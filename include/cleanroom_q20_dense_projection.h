#ifndef CLEANROOM_Q20_DENSE_PROJECTION_H
#define CLEANROOM_Q20_DENSE_PROJECTION_H

#include "cleanroom_static_model_view.h"

#include <stdint.h>

typedef enum {
    CR_Q20_DENSE_OK = 0,
    CR_Q20_DENSE_INVALID_ARGUMENT,
    CR_Q20_DENSE_UNSUPPORTED_PROFILE,
    CR_Q20_DENSE_INVALID_PROJECTION,
    CR_Q20_DENSE_UNSUPPORTED_DIMENSION,
} cr_q20_dense_status;

cr_q20_dense_status cr_q20_dense_project(
    const cr_model_projection *projection,
    const int32_t *input,
    int32_t *output);

#endif /* CLEANROOM_Q20_DENSE_PROJECTION_H */
