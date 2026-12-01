#include "cleanroom_q20_residual.h"
#include "cleanroom_q20_dense_projection.h"
#include <limits.h>
static int32_t sat(long long v){if(v>INT32_MAX)return INT32_MAX;if(v<INT32_MIN)return INT32_MIN;return (int32_t)v;}
cr_q20_residual_status cr_q20_project_add(const int32_t *r,const int32_t *in,const cr_model_projection *p,int32_t *w,int32_t *out){uint32_t i;if(!r||!in||!p||!w||!out)return CR_Q20_RESIDUAL_INVALID_ARGUMENT;if(cr_q20_dense_project(p,in,w)!=CR_Q20_DENSE_OK)return CR_Q20_RESIDUAL_PROJECTION_FAILURE;for(i=0;i<p->output_dim;i++)out[i]=sat((long long)r[i]+w[i]);return CR_Q20_RESIDUAL_OK;}
