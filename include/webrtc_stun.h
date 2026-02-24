/**
 * @file webrtc_stun.h
 * @brief STUN (Session Traversal Utilities for NAT) protocol implementation
 * 
 * Provides STUN binding requests for NAT traversal and public IP discovery.
 */

#ifndef WEBRTC_STUN_H
#define WEBRTC_STUN_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** STUN magic cookie (RFC 5389) */
#define STUN_MAGIC_COOKIE 0x2112A442

/** STUN message types */
#define STUN_BINDING_REQUEST 0x0001
#define STUN_BINDING_RESPONSE 0x0101

/** STUN attribute types */
#define STUN_ATTR_MAPPED_ADDRESS 0x0001
#define STUN_ATTR_XOR_MAPPED_ADDRESS 0x0020
#define STUN_ATTR_USERNAME 0x0006
#define STUN_ATTR_MESSAGE_INTEGRITY 0x0008
#define STUN_ATTR_FINGERPRINT 0x8028

/** STUN message header */
typedef struct {
    uint16_t type;              /**< Message type */
    uint16_t length;            /**< Message length (excluding header) */
    uint32_t magic_cookie;      /**< Magic cookie */
    uint8_t transaction_id[12]; /**< Transaction ID */
} stun_header_t;

/** STUN address (IP:port) */
typedef struct {
    char host[256];   /**< IP address string */
    uint16_t port;    /**< Port number */
} stun_address_t;

/**
 * Create STUN binding request
 * @param buf Output buffer for STUN message
 * @param len Buffer length
 * @param transaction_id 12-byte transaction ID
 * @return Message length on success, -1 on failure
 */
int stun_create_binding_request(uint8_t *buf, size_t len, const uint8_t *transaction_id);

/**
 * Parse STUN binding response
 * @param buf STUN message buffer
 * @param len Message length
 * @param addr Output mapped address
 * @return 0 on success, -1 on failure
 */
int stun_parse_binding_response(const uint8_t *buf, size_t len, stun_address_t *addr);

/**
 * Send STUN request and get mapped address
 * @param server STUN server hostname
 * @param port STUN server port
 * @param mapped_addr Output mapped address
 * @return 0 on success, -1 on failure
 */
int stun_send_request(const char *server, uint16_t port, stun_address_t *mapped_addr);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_STUN_H */
