#include "cleanroom_q20_classifier.h"

#include <stdint.h>
#include <stdio.h>

#define Q20 INT32_C(1048576)
#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    static const int32_t weights[] = { Q20, -Q20, 2 * Q20 };
    const cr_model_projection classifier = {
        weights, 1, 3, CR_MODEL_VIEW_DENSE_Q20_V1, sizeof(weights)
    };
    const int32_t input[] = { Q20 };
    int32_t scores[3] = { 0, 0, 0 };
    int32_t ties[] = { 4, 7, 7, 6 };
    uint32_t token = 99;

    CHECK(cr_q20_classifier_predict(&classifier, input, scores, &token) ==
          CR_Q20_CLASSIFIER_OK);
    CHECK(scores[0] == Q20 && scores[1] == -Q20 && scores[2] == 2 * Q20);
    CHECK(token == 2);
    CHECK(cr_q20_argmax_lowest(ties, 4, &token) == CR_Q20_CLASSIFIER_OK);
    CHECK(token == 1);
    token = 55;
    CHECK(cr_q20_argmax_lowest(ties, 0, &token) ==
          CR_Q20_CLASSIFIER_INVALID_ARGUMENT);
    CHECK(token == 55);
    puts("cleanroom_q20_classifier: PASS");
    return 0;
}
