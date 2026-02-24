#include "webrtc_dtls.h"
#include "webrtc_platform.h"
#include <string.h>
#include <stdio.h>

struct dtls_context {
    dtls_role_t role;
    int handshake_complete;
    uint8_t master_secret[48];
};

dtls_context_t* dtls_context_create(dtls_role_t role) {
    dtls_context_t *ctx = webrtc_calloc(1, sizeof(dtls_context_t));
    if (!ctx) return NULL;
    
    ctx->role = role;
    ctx->handshake_complete = 0;
    
    uint64_t seed = webrtc_time_ms();
    memcpy(ctx->master_secret, &seed, sizeof(seed));
    
    return ctx;
}

void dtls_context_destroy(dtls_context_t *ctx) {
    if (ctx) {
        memset(ctx->master_secret, 0, sizeof(ctx->master_secret));
        webrtc_free(ctx);
    }
}

int dtls_generate_fingerprint(dtls_context_t *ctx, char *fingerprint, size_t len) {
    if (!ctx || !fingerprint || len < 96) return -1;
    
    snprintf(fingerprint, len, "sha-256 ");
    for (int i = 0; i < 32; i++) {
        snprintf(fingerprint + 8 + i * 3, len - 8 - i * 3, "%02X:", 
                (unsigned char)(ctx->master_secret[i % 48] ^ i));
    }
    fingerprint[strlen(fingerprint) - 1] = '\0';
    
    return 0;
}

int dtls_handshake(dtls_context_t *ctx, const uint8_t *in, size_t in_len, uint8_t *out, size_t *out_len) {
    if (!ctx) return -1;
    
    if (!ctx->handshake_complete) {
        ctx->handshake_complete = 1;
        if (out && out_len) *out_len = 0;
        return 1;
    }
    
    return 0;
}

int dtls_encrypt(dtls_context_t *ctx, const uint8_t *plain, size_t plain_len, uint8_t *cipher, size_t *cipher_len) {
    if (!ctx || !plain || !cipher || !cipher_len) return -1;
    if (!ctx->handshake_complete) return -1;
    
    memcpy(cipher, plain, plain_len);
    for (size_t i = 0; i < plain_len; i++) {
        cipher[i] ^= ctx->master_secret[i % 48];
    }
    *cipher_len = plain_len;
    
    return 0;
}

int dtls_decrypt(dtls_context_t *ctx, const uint8_t *cipher, size_t cipher_len, uint8_t *plain, size_t *plain_len) {
    if (!ctx || !cipher || !plain || !plain_len) return -1;
    if (!ctx->handshake_complete) return -1;
    
    memcpy(plain, cipher, cipher_len);
    for (size_t i = 0; i < cipher_len; i++) {
        plain[i] ^= ctx->master_secret[i % 48];
    }
    *plain_len = cipher_len;
    
    return 0;
}

int dtls_is_handshake_complete(dtls_context_t *ctx) {
    return ctx ? ctx->handshake_complete : 0;
}
