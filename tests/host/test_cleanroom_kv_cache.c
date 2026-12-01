#include "cleanroom_kv_cache.h"
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t words[64]={0},k[]={1,2},v[]={3,4};cr_kv_cache c;if(cr_kv_cache_init(&c,words,64,1,2)!=CR_KV_OK)return 1;if(cr_kv_cache_append(&c,0,0,k,v)!=CR_KV_OK)return 2;if(cr_kv_cache_get(&c,0,0,0)[1]!=2||cr_kv_cache_get(&c,0,0,1)[0]!=3)return 3;if(cr_kv_cache_append(&c,0,16,k,v)!=CR_KV_OUT_OF_RANGE||words[0]!=1)return 4;if(cr_kv_cache_clear_entry(&c,0,0)!=CR_KV_OK||words[0])return 6;cr_kv_cache_reset(&c);if(words[0])return 5;puts("cleanroom_kv_cache: PASS");return 0;}
