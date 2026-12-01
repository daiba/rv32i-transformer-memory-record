#ifndef CLEANROOM_Q20_EMBEDDING_H
#define CLEANROOM_Q20_EMBEDDING_H
#include "cleanroom_static_model_view.h"
#include <stdint.h>
typedef enum { CR_Q20_EMBEDDING_OK=0, CR_Q20_EMBEDDING_INVALID_ARGUMENT, CR_Q20_EMBEDDING_TOKEN_OUT_OF_RANGE, CR_Q20_EMBEDDING_INVALID_TENSOR } cr_q20_embedding_status;
cr_q20_embedding_status cr_q20_embedding_lookup(const cr_model_q20_tensor *table,uint32_t token,int32_t *output);
#endif
