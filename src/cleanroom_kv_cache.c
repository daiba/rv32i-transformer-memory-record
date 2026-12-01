#include "cleanroom_kv_cache.h"
static void clear_words(int32_t *d,size_t n){while(n--)*d++=0;}
static void copy_words(int32_t *d,const int32_t *s,size_t n){while(n--)*d++=*s++;}
static size_t required(uint32_t layers, uint32_t dim) { return (size_t)layers * CR_KV_CACHE_CAPACITY * 2u * dim; }
static int valid(const cr_kv_cache *c) { return c && c->words && c->layers && c->kv_dim && c->word_count == required(c->layers,c->kv_dim); }
static size_t offset(const cr_kv_cache *c,uint32_t l,uint32_t p,uint32_t v) { return (((size_t)l*CR_KV_CACHE_CAPACITY+p)*2u+v)*c->kv_dim; }
cr_kv_status cr_kv_cache_init(cr_kv_cache *c,int32_t *w,size_t n,uint32_t l,uint32_t d) { if(!c||!w||!l||!d||n!=required(l,d)) return CR_KV_INVALID_ARGUMENT; c->words=w;c->word_count=n;c->layers=l;c->kv_dim=d;cr_kv_cache_reset(c);return CR_KV_OK; }
void cr_kv_cache_reset(cr_kv_cache *c) { if(valid(c)) clear_words(c->words,c->word_count); }
cr_kv_status cr_kv_cache_append(cr_kv_cache *c,uint32_t l,uint32_t p,const int32_t *k,const int32_t *v) { if(!valid(c)||!k||!v) return CR_KV_INVALID_ARGUMENT; if(l>=c->layers||p>=CR_KV_CACHE_CAPACITY) return CR_KV_OUT_OF_RANGE; copy_words(c->words+offset(c,l,p,0),k,c->kv_dim);copy_words(c->words+offset(c,l,p,1),v,c->kv_dim);return CR_KV_OK; }
cr_kv_status cr_kv_cache_clear_entry(cr_kv_cache *c,uint32_t l,uint32_t p) { if(!valid(c)) return CR_KV_INVALID_ARGUMENT; if(l>=c->layers||p>=CR_KV_CACHE_CAPACITY) return CR_KV_OUT_OF_RANGE; clear_words(c->words+offset(c,l,p,0),2u*c->kv_dim); return CR_KV_OK; }
const int32_t *cr_kv_cache_get(const cr_kv_cache *c,uint32_t l,uint32_t p,uint32_t v) { if(!valid(c)||l>=c->layers||p>=CR_KV_CACHE_CAPACITY||v>1) return 0; return c->words+offset(c,l,p,v); }
