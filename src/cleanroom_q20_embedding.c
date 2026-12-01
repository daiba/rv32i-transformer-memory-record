#include "cleanroom_q20_embedding.h"
#include <stddef.h>
cr_q20_embedding_status cr_q20_embedding_lookup(const cr_model_q20_tensor *t,uint32_t token,int32_t *out){uint32_t i;if(!t||!out||!t->data)return CR_Q20_EMBEDDING_INVALID_ARGUMENT;if(!t->rows||!t->columns||t->bytes!=(size_t)t->rows*t->columns*sizeof(int32_t))return CR_Q20_EMBEDDING_INVALID_TENSOR;if(token>=t->rows)return CR_Q20_EMBEDDING_TOKEN_OUT_OF_RANGE;for(i=0;i<t->columns;i++)out[i]=t->data[(size_t)token*t->columns+i];return CR_Q20_EMBEDDING_OK;}
