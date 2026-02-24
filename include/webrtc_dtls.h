/**
 * @file webrtc_dtls.h
 * @brief DTLS (Datagram Transport Layer Security) implementation
 * 
 * Provides DTLS handshake and encryption for secure WebRTC connections.
 */

#ifndef WEBRTC_DTLS_H
#define WEBRTC_DTLS_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Opaque DTLS context structure */
typedef struct dtls_context dtls_context_t;

/** DTLS role in handshake */
typedef enum {
    DTLS_ROLE_CLIENT,  /**< Act as DTLS client */
    DTLS_ROLE_SERVER   /**< Act as DTLS server */
} dtls_role_t;

/**
 * Create a new DTLS context
 * @param role DTLS role (client or server)
 * @return DTLS context or NULL on failure
 */
dtls_context_t* dtls_context_create(dtls_role_t role);

/**
 * Destroy DTLS context and free resources
 * @param ctx DTLS context to destroy
 */
void dtls_context_destroy(dtls_context_t *ctx);

/**
 * Generate certificate fingerprint for SDP
 * @param ctx DTLS context
 * @param fingerprint Output buffer for fingerprint string
 * @param len Buffer length (minimum 96 bytes)
 * @return 0 on success, -1 on failure
 */
int dtls_generate_fingerprint(dtls_context_t *ctx, char *fingerprint, size_t len);

/**
 * Perform DTLS handshake step
 * @param ctx DTLS context
 * @param in Input handshake data
 * @param in_len Input data length
 * @param out Output handshake data
 * @param out_len Output data length
 * @return 1 if handshake complete, 0 if in progress, -1 on error
 */
int dtls_handshake(dtls_context_t *ctx, const uint8_t *in, size_t in_len, uint8_t *out, size_t *out_len);

/**
 * Encrypt data using DTLS
 * @param ctx DTLS context
 * @param plain Plaintext data
 * @param plain_len Plaintext length
 * @param cipher Output ciphertext buffer
 * @param cipher_len Output ciphertext length
 * @return 0 on success, -1 on failure
 */
int dtls_encrypt(dtls_context_t *ctx, const uint8_t *plain, size_t plain_len, uint8_t *cipher, size_t *cipher_len);

/**
 * Decrypt data using DTLS
 * @param ctx DTLS context
 * @param cipher Ciphertext data
 * @param cipher_len Ciphertext length
 * @param plain Output plaintext buffer
 * @param plain_len Output plaintext length
 * @return 0 on success, -1 on failure
 */
int dtls_decrypt(dtls_context_t *ctx, const uint8_t *cipher, size_t cipher_len, uint8_t *plain, size_t *plain_len);

/**
 * Check if DTLS handshake is complete
 * @param ctx DTLS context
 * @return 1 if complete, 0 otherwise
 */
int dtls_is_handshake_complete(dtls_context_t *ctx);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_DTLS_H */
