/**
 * @file webrtc_ice.h
 * @brief ICE (Interactive Connectivity Establishment) protocol implementation
 * 
 * Handles NAT traversal, candidate gathering, and connectivity checks.
 */

#ifndef WEBRTC_ICE_H
#define WEBRTC_ICE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** ICE candidate types */
typedef enum {
    ICE_CANDIDATE_HOST,   /**< Host candidate (local address) */
    ICE_CANDIDATE_SRFLX,  /**< Server reflexive candidate (STUN) */
    ICE_CANDIDATE_RELAY   /**< Relay candidate (TURN) */
} ice_candidate_type_t;

/** ICE candidate information */
typedef struct {
    char foundation[32];        /**< Candidate foundation */
    uint32_t priority;          /**< Candidate priority */
    char ip[64];                /**< IP address */
    uint16_t port;              /**< Port number */
    ice_candidate_type_t type;  /**< Candidate type */
    char related_address[64];   /**< Related address for srflx/relay */
    uint16_t related_port;      /**< Related port for srflx/relay */
} ice_candidate_info_t;

/** Opaque ICE agent structure */
typedef struct ice_agent ice_agent_t;

/**
 * Create a new ICE agent
 * @param stun_servers Array of STUN server URLs
 * @param count Number of STUN servers
 * @return ICE agent or NULL on failure
 */
ice_agent_t* ice_agent_create(const char **stun_servers, int count);

/**
 * Destroy ICE agent and free resources
 * @param agent ICE agent to destroy
 */
void ice_agent_destroy(ice_agent_t *agent);

/**
 * Gather local ICE candidates
 * @param agent ICE agent
 * @return Number of candidates gathered, -1 on error
 */
int ice_agent_gather_candidates(ice_agent_t *agent);

/**
 * Get gathered ICE candidates
 * @param agent ICE agent
 * @param candidates Output buffer for candidates
 * @param max_count Maximum number of candidates to retrieve
 * @return Number of candidates retrieved
 */
int ice_agent_get_candidates(ice_agent_t *agent, ice_candidate_info_t *candidates, int max_count);

/**
 * Add remote ICE candidate
 * @param agent ICE agent
 * @param candidate Remote candidate to add
 * @return 0 on success, -1 on failure
 */
int ice_agent_add_remote_candidate(ice_agent_t *agent, const ice_candidate_info_t *candidate);

/**
 * Start ICE connectivity checks
 * @param agent ICE agent
 * @return 0 on success, -1 on failure
 */
int ice_agent_start_connectivity_checks(ice_agent_t *agent);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_ICE_H */
