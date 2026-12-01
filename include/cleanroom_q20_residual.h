#ifndef CLEANROOM_Q20_RESIDUAL_H
#define CLEANROOM_Q20_RESIDUAL_H
#include "cleanroom_static_model_view.h"
#include <stdint.h>
typedef enum { CR_Q20_RESIDUAL_OK=0, CR_Q20_RESIDUAL_INVALID_ARGUMENT, CR_Q20_RESIDUAL_PROJECTION_FAILURE } cr_q20_residual_status;
cr_q20_residual_status cr_q20_project_add(const int32_t *residual,const int32_t *input,const cr_model_projection *projection,int32_t *workspace,int32_t *output);
#endif
