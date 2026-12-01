#ifndef CLEANROOM_Q20_CLASSIFIER_H
#define CLEANROOM_Q20_CLASSIFIER_H

#include "cleanroom_q20_dense_projection.h"

#include <stdint.h>

typedef enum {
    CR_Q20_CLASSIFIER_OK = 0,
    CR_Q20_CLASSIFIER_INVALID_ARGUMENT,
    CR_Q20_CLASSIFIER_PROJECTION_FAILURE,
} cr_q20_classifier_status;

/* Selects the lowest index whose score is maximal. */
cr_q20_classifier_status cr_q20_argmax_lowest(const int32_t *scores,
                                               uint32_t count,
                                               uint32_t *token_id);

/* Writes one Q20 score per classifier output and its deterministic argmax. */
cr_q20_classifier_status cr_q20_classifier_predict(
    const cr_model_projection *classifier, const int32_t *input,
    int32_t *scores, uint32_t *token_id);

#endif /* CLEANROOM_Q20_CLASSIFIER_H */
