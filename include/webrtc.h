/**
 * @file webrtc.h
 * @brief Main WebRTC API - PeerConnection and DataChannel
 * 
 * This is the primary API for creating WebRTC peer connections,
 * managing SDP offers/answers, and handling data channels.
 */

#ifndef WEBRTC_H
#define WEBRTC_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Version information */
#define WEBRTC_VERSION_MAJOR 0
#define WEBRTC_VERSION_MINOR 1
#define WEBRTC_VERSION_PATCH 0

/** Return codes */
typedef enum {
    WEBRTC_OK = 0,                    /**< Success */
    WEBRTC_ERROR = -1,                /**< General error */
    WEBRTC_ERROR_INVALID_PARAM = -2,  /**< Invalid parameter */
    WEBRTC_ERROR_NO_MEMORY = -3,      /**< Out of memory */
    WEBRTC_ERROR_NOT_SUPPORTED = -4,  /**< Feature not supported */
    WEBRTC_ERROR_TIMEOUT = -5         /**< Operation timeout */
} webrtc_error_t;

/* Forward declarations */
typedef struct webrtc_peer_connection webrtc_peer_connection_t;
typedef struct webrtc_data_channel webrtc_data_channel_t;
typedef struct webrtc_media_stream webrtc_media_stream_t;

/** ICE candidate */
typedef struct {
    char *candidate;       /**< Candidate string */
    char *sdp_mid;         /**< Media stream ID */
    int sdp_mline_index;   /**< Media line index */
} webrtc_ice_candidate_t;

/** SDP types */
typedef enum {
    WEBRTC_SDP_OFFER,   /**< SDP offer */
    WEBRTC_SDP_ANSWER   /**< SDP answer */
} webrtc_sdp_type_t;

/** Session description (SDP) */
typedef struct {
    webrtc_sdp_type_t type;  /**< SDP type (offer/answer) */
    char *sdp;               /**< SDP string */
} webrtc_session_description_t;

/** Event callbacks */
typedef struct {
    /** Called when new ICE candidate is discovered */
    void (*on_ice_candidate)(webrtc_peer_connection_t *pc, const webrtc_ice_candidate_t *candidate, void *userdata);
    /** Called when ICE connection state changes */
    void (*on_ice_connection_state_change)(webrtc_peer_connection_t *pc, int state, void *userdata);
    /** Called when new data channel is created */
    void (*on_data_channel)(webrtc_peer_connection_t *pc, webrtc_data_channel_t *channel, void *userdata);
    /** Called when new media track is added */
    void (*on_track)(webrtc_peer_connection_t *pc, webrtc_media_stream_t *stream, void *userdata);
} webrtc_callbacks_t;

/** PeerConnection configuration */
typedef struct {
    char **ice_servers;      /**< Array of ICE server URLs (STUN/TURN) */
    int ice_server_count;    /**< Number of ICE servers */
} webrtc_config_t;

/* Library initialization */

/**
 * Initialize WebRTC library
 * @return WEBRTC_OK on success
 */
int webrtc_init(void);

/**
 * Cleanup WebRTC library resources
 */
void webrtc_cleanup(void);

/* PeerConnection API */

/**
 * Create a new peer connection
 * @param config Configuration with ICE servers
 * @param callbacks Event callbacks
 * @param userdata User data passed to callbacks
 * @return PeerConnection or NULL on failure
 */
webrtc_peer_connection_t* webrtc_create_peer_connection(const webrtc_config_t *config, 
                                                         const webrtc_callbacks_t *callbacks,
                                                         void *userdata);

/**
 * Destroy peer connection and free resources
 * @param pc PeerConnection to destroy
 */
void webrtc_destroy_peer_connection(webrtc_peer_connection_t *pc);

/**
 * Create SDP offer
 * @param pc PeerConnection
 * @param desc Output session description
 * @return WEBRTC_OK on success
 */
int webrtc_create_offer(webrtc_peer_connection_t *pc, webrtc_session_description_t **desc);

/**
 * Create SDP answer
 * @param pc PeerConnection
 * @param desc Output session description
 * @return WEBRTC_OK on success
 */
int webrtc_create_answer(webrtc_peer_connection_t *pc, webrtc_session_description_t **desc);

/**
 * Set local session description
 * @param pc PeerConnection
 * @param desc Session description
 * @return WEBRTC_OK on success
 */
int webrtc_set_local_description(webrtc_peer_connection_t *pc, const webrtc_session_description_t *desc);

/**
 * Set remote session description
 * @param pc PeerConnection
 * @param desc Session description
 * @return WEBRTC_OK on success
 */
int webrtc_set_remote_description(webrtc_peer_connection_t *pc, const webrtc_session_description_t *desc);

/**
 * Add ICE candidate
 * @param pc PeerConnection
 * @param candidate ICE candidate
 * @return WEBRTC_OK on success
 */
int webrtc_add_ice_candidate(webrtc_peer_connection_t *pc, const webrtc_ice_candidate_t *candidate);

/* DataChannel API */

/**
 * Create data channel
 * @param pc PeerConnection
 * @param label Channel label
 * @return DataChannel or NULL on failure
 */
webrtc_data_channel_t* webrtc_create_data_channel(webrtc_peer_connection_t *pc, const char *label);

/**
 * Send data through channel
 * @param channel DataChannel
 * @param data Data to send
 * @param len Data length
 * @return WEBRTC_OK on success
 */
int webrtc_data_channel_send(webrtc_data_channel_t *channel, const uint8_t *data, size_t len);

/**
 * Close data channel
 * @param channel DataChannel to close
 */
void webrtc_data_channel_close(webrtc_data_channel_t *channel);

/* Memory management */

/**
 * Free session description
 * @param desc Session description to free
 */
void webrtc_free_session_description(webrtc_session_description_t *desc);

/**
 * Free ICE candidate
 * @param candidate ICE candidate to free
 */
void webrtc_free_ice_candidate(webrtc_ice_candidate_t *candidate);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_H */
