/**
 * @file webrtc_sctp.h
 * @brief SCTP (Stream Control Transmission Protocol) for data channels
 * 
 * Provides reliable data channel transport over DTLS.
 */

#ifndef WEBRTC_SCTP_H
#define WEBRTC_SCTP_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Opaque SCTP context structure */
typedef struct sctp_context sctp_context_t;

/**
 * Callback for received SCTP data
 * @param userdata User-provided data pointer
 * @param stream_id SCTP stream ID
 * @param data Received data
 * @param len Data length
 */
typedef void (*sctp_data_callback_t)(void *userdata, uint16_t stream_id, const uint8_t *data, size_t len);

/**
 * Create SCTP context
 * @param local_port Local SCTP port
 * @param remote_port Remote SCTP port
 * @return SCTP context or NULL on failure
 */
sctp_context_t* sctp_context_create(uint16_t local_port, uint16_t remote_port);

/**
 * Destroy SCTP context and free resources
 * @param ctx SCTP context to destroy
 */
void sctp_context_destroy(sctp_context_t *ctx);

/**
 * Establish SCTP connection
 * @param ctx SCTP context
 * @return 0 on success, -1 on failure
 */
int sctp_connect(sctp_context_t *ctx);

/**
 * Send data on SCTP stream
 * @param ctx SCTP context
 * @param stream_id Stream ID
 * @param data Data to send
 * @param len Data length
 * @return Number of bytes sent, -1 on failure
 */
int sctp_send(sctp_context_t *ctx, uint16_t stream_id, const uint8_t *data, size_t len);

/**
 * Process received SCTP packet
 * @param ctx SCTP context
 * @param packet Received packet
 * @param len Packet length
 * @return 0 on success, -1 on failure
 */
int sctp_receive(sctp_context_t *ctx, const uint8_t *packet, size_t len);

/**
 * Set callback for received data
 * @param ctx SCTP context
 * @param callback Data callback function
 * @param userdata User data pointer passed to callback
 */
void sctp_set_data_callback(sctp_context_t *ctx, sctp_data_callback_t callback, void *userdata);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_SCTP_H */
