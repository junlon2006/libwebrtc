/**
 * @file webrtc_sdp.h
 * @brief SDP (Session Description Protocol) parser and generator
 * 
 * Handles SDP parsing, generation, and manipulation for WebRTC signaling.
 */

#ifndef WEBRTC_SDP_H
#define WEBRTC_SDP_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Media types */
typedef enum {
    SDP_MEDIA_AUDIO,        /**< Audio media */
    SDP_MEDIA_VIDEO,        /**< Video media */
    SDP_MEDIA_APPLICATION   /**< Application media (data channel) */
} sdp_media_type_t;

/** Codec information */
typedef struct {
    char codec[32];      /**< Codec name */
    int payload_type;    /**< RTP payload type */
    int clock_rate;      /**< Clock rate in Hz */
    int channels;        /**< Number of channels */
} sdp_codec_t;

/** Media section */
typedef struct {
    sdp_media_type_t type;    /**< Media type */
    uint16_t port;            /**< Port number */
    char protocol[32];        /**< Transport protocol */
    sdp_codec_t codecs[8];    /**< Codec list */
    int codec_count;          /**< Number of codecs */
    char ice_ufrag[64];       /**< ICE username fragment */
    char ice_pwd[64];         /**< ICE password */
    char fingerprint[128];    /**< DTLS fingerprint */
    char setup[16];           /**< DTLS setup role */
    char mid[32];             /**< Media ID */
} sdp_media_t;

/** SDP session */
typedef struct {
    char origin[256];         /**< Origin line (o=) */
    char session_name[128];   /**< Session name (s=) */
    sdp_media_t media[8];     /**< Media sections */
    int media_count;          /**< Number of media sections */
} sdp_session_t;

/**
 * Parse SDP string into session structure
 * @param sdp_str SDP string to parse
 * @param session Output session structure
 * @return 0 on success, -1 on failure
 */
int sdp_parse(const char *sdp_str, sdp_session_t *session);

/**
 * Generate SDP string from session structure
 * @param session Session structure
 * @param buf Output buffer for SDP string
 * @param len Buffer length
 * @return Number of bytes written, -1 on failure
 */
int sdp_generate(const sdp_session_t *session, char *buf, size_t len);

/**
 * Add media section to session
 * @param session Session structure
 * @param type Media type
 * @param port Port number
 * @return 0 on success, -1 on failure
 */
int sdp_add_media(sdp_session_t *session, sdp_media_type_t type, uint16_t port);

/**
 * Add ICE credentials to media section
 * @param media Media section
 * @param ufrag ICE username fragment
 * @param pwd ICE password
 * @return 0 on success, -1 on failure
 */
int sdp_add_ice_credentials(sdp_media_t *media, const char *ufrag, const char *pwd);

/**
 * Add DTLS fingerprint to media section
 * @param media Media section
 * @param fingerprint DTLS fingerprint string
 * @return 0 on success, -1 on failure
 */
int sdp_add_fingerprint(sdp_media_t *media, const char *fingerprint);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_SDP_H */
