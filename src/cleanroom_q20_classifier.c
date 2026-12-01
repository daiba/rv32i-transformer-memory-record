#include "cleanroom_q20_classifier.h"

cr_q20_classifier_status cr_q20_argmax_lowest(const int32_t *scores,
                                               uint32_t count,
                                               uint32_t *token_id)
{
    uint32_t index;
    uint32_t best;

    if (scores == 0 || token_id == 0 || count == 0) {
        return CR_Q20_CLASSIFIER_INVALID_ARGUMENT;
    }

    best = 0;
    for (index = 1; index < count; index++) {
        if (scores[index] > scores[best]) {
            best = index;
        }
    }
    *token_id = best;
    return CR_Q20_CLASSIFIER_OK;
}

cr_q20_classifier_status cr_q20_classifier_predict(
    const cr_model_projection *classifier, const int32_t *input,
    int32_t *scores, uint32_t *token_id)
{
    cr_q20_dense_status dense_status;

    if (classifier == 0 || input == 0 || scores == 0 || token_id == 0) {
        return CR_Q20_CLASSIFIER_INVALID_ARGUMENT;
    }
    dense_status = cr_q20_dense_project(classifier, input, scores);
    if (dense_status != CR_Q20_DENSE_OK) {
        return CR_Q20_CLASSIFIER_PROJECTION_FAILURE;
    }
    return cr_q20_argmax_lowest(scores, classifier->output_dim, token_id);
}
