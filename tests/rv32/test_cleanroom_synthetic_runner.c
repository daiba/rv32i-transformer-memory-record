#include "cleanroom_synthetic_runner.h"
#include <stdint.h>
#define Q20 INT32_C(1048576)
#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
static const int32_t embedding_data[] = { Q20, 2 * Q20 };
static const int32_t one[] = { Q20 };
static const int32_t classifier_data[] = { Q20, Q20 };
static const cr_model_layer_view layers[] = {{
 {one,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)},
 {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,sizeof(one)},
 {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}, {one,1,1,1,sizeof(one)}
}};
static const cr_synthetic_runner_view view = {
 2,1,1,1,1,CR_SYNTHETIC_RUNNER_PROFILE_Q20_DENSE_V1,
 CR_SYNTHETIC_RUNNER_WORKSPACE_Q20_DENSE_V1,1,1,16,
 {embedding_data,2,1,sizeof(embedding_data)},
 {classifier_data,1,2,CR_MODEL_VIEW_DENSE_Q20_V1,sizeof(classifier_data)},layers
};
int main(void) {
 static int32_t cache[32]; int32_t a[1],na[1],an[1],q[1],k[1],v[1],s[16],p[16],at[1],aw[1],fn[1],ha[1],hb[1],fw[1],cs[2];
 cr_synthetic_runner_workspace w={a,na,an,q,k,v,s,p,at,aw,fn,ha,hb,fw,cs};
 cr_synthetic_runner_state state; cr_synthetic_runner_result r={9,9}; uint32_t i;
 CHECK(cr_synthetic_runner_init(&state,&view,&w,cache,32)==CR_SYNTHETIC_RUNNER_OK);
 CHECK(cr_synthetic_runner_step(&state,0,&r)==CR_SYNTHETIC_RUNNER_OK);
 CHECK(r.accepted_position==0 && r.token_id==0);
 CHECK(cr_synthetic_runner_step(&state,2,&r)==CR_SYNTHETIC_RUNNER_TOKEN_OUT_OF_RANGE);
 CHECK(state.accepted_positions==1);
 cr_synthetic_runner_reset(&state);
 for(i=0;i<CR_KV_CACHE_CAPACITY;i++) CHECK(cr_synthetic_runner_step(&state,1,&r)==CR_SYNTHETIC_RUNNER_OK);
 CHECK(cr_synthetic_runner_step(&state,1,&r)==CR_SYNTHETIC_RUNNER_CAPACITY_EXHAUSTED);
 return 0;
}
