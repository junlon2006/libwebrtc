#include "webrtc_srtp.h"
#include "webrtc_platform.h"
#include <string.h>

#define SRTP_AUTH_TAG_LEN 10

struct srtp_context {
    uint8_t key[32];
    size_t key_len;
};

srtp_context_t* srtp_context_create(const uint8_t *key, size_t key_len) {
    if (!key || key_len > 32) return NULL;
    
    srtp_context_t *ctx = webrtc_calloc(1, sizeof(srtp_context_t));
    if (!ctx) return NULL;
    
    memcpy(ctx->key, key, key_len);
    ctx->key_len = key_len;
    
    return ctx;
}

void srtp_context_destroy(srtp_context_t *ctx) {
    if (ctx) {
        memset(ctx->key, 0, sizeof(ctx->key));
        webrtc_free(ctx);
    }
}

int srtp_protect(srtp_context_t *ctx, uint8_t *rtp, size_t *len, size_t max_len) {
    if (!ctx || !rtp || !len) return -1;
    if (*len + SRTP_AUTH_TAG_LEN > max_len) return -1;
    
    for (size_t i = 0; i < *len; i++) {
        rtp[i] ^= ctx->key[i % ctx->key_len];
    }
    
    for (int i = 0; i < SRTP_AUTH_TAG_LEN; i++) {
        rtp[*len + i] = ctx->key[i % ctx->key_len];
    }
    *len += SRTP_AUTH_TAG_LEN;
    
    return 0;
}

int srtp_unprotect(srtp_context_t *ctx, uint8_t *srtp, size_t *len) {
    if (!ctx || !srtp || !len) return -1;
    if (*len < SRTP_AUTH_TAG_LEN) return -1;
    
    *len -= SRTP_AUTH_TAG_LEN;
    
    for (size_t i = 0; i < *len; i++) {
        srtp[i] ^= ctx->key[i % ctx->key_len];
    }
    
    return 0;
}
