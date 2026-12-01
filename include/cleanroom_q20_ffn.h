#ifndef CLEANROOM_Q20_FFN_H
#define CLEANROOM_Q20_FFN_H

#include "cleanroom_static_model_view.h"

#include <stdint.h>

typedef enum {
    CR_Q20_FFN_OK = 0,
    CR_Q20_FFN_INVALID_ARGUMENT,
    CR_Q20_FFN_INVALID_SHAPE,
    CR_Q20_FFN_PROJECTION_FAILURE,
} cr_q20_ffn_status;

cr_q20_ffn_status cr_q20_ffn_apply(
    const int32_t *input,
    const cr_model_projection *input_projection,
    const cr_model_projection *gate_projection,
    const cr_model_projection *output_projection,
    int32_t *hidden_activation,
    int32_t *hidden_gate,
    int32_t *output);

#endif /* CLEANROOM_Q20_FFN_H */
