/**
 * @file webrtc_srtp.h
 * @brief SRTP (Secure Real-time Transport Protocol) implementation
 * 
 * Provides RTP/RTCP packet encryption and authentication.
 */

#ifndef WEBRTC_SRTP_H
#define WEBRTC_SRTP_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Opaque SRTP context structure */
typedef struct srtp_context srtp_context_t;

/**
 * Create SRTP context with encryption key
 * @param key Encryption key
 * @param key_len Key length in bytes
 * @return SRTP context or NULL on failure
 */
srtp_context_t* srtp_context_create(const uint8_t *key, size_t key_len);

/**
 * Destroy SRTP context and free resources
 * @param ctx SRTP context to destroy
 */
void srtp_context_destroy(srtp_context_t *ctx);

/**
 * Protect RTP packet (encrypt and add authentication tag)
 * @param ctx SRTP context
 * @param rtp RTP packet buffer (in/out)
 * @param len Packet length (in/out)
 * @param max_len Maximum buffer size
 * @return 0 on success, -1 on failure
 */
int srtp_protect(srtp_context_t *ctx, uint8_t *rtp, size_t *len, size_t max_len);

/**
 * Unprotect SRTP packet (verify and decrypt)
 * @param ctx SRTP context
 * @param srtp SRTP packet buffer (in/out)
 * @param len Packet length (in/out)
 * @return 0 on success, -1 on failure
 */
int srtp_unprotect(srtp_context_t *ctx, uint8_t *srtp, size_t *len);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_SRTP_H */
