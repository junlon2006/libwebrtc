#include "webrtc_ice.h"
#include "webrtc_stun.h"
#include "webrtc_platform.h"
#include <string.h>
#include <stdio.h>

#define MAX_CANDIDATES 16

struct ice_agent {
    char **stun_servers;
    int stun_server_count;
    ice_candidate_info_t local_candidates[MAX_CANDIDATES];
    int local_candidate_count;
    ice_candidate_info_t remote_candidates[MAX_CANDIDATES];
    int remote_candidate_count;
};

ice_agent_t* ice_agent_create(const char **stun_servers, int count) {
    ice_agent_t *agent = webrtc_calloc(1, sizeof(ice_agent_t));
    if (!agent) return NULL;
    
    if (count > 0) {
        agent->stun_servers = webrtc_calloc(count, sizeof(char*));
        for (int i = 0; i < count; i++) {
            size_t len = strlen(stun_servers[i]) + 1;
            agent->stun_servers[i] = webrtc_malloc(len);
            memcpy(agent->stun_servers[i], stun_servers[i], len);
        }
        agent->stun_server_count = count;
    }
    
    return agent;
}

void ice_agent_destroy(ice_agent_t *agent) {
    if (!agent) return;
    
    if (agent->stun_servers) {
        for (int i = 0; i < agent->stun_server_count; i++) {
            webrtc_free(agent->stun_servers[i]);
        }
        webrtc_free(agent->stun_servers);
    }
    
    webrtc_free(agent);
}

int ice_agent_gather_candidates(ice_agent_t *agent) {
    if (!agent) return -1;
    
    agent->local_candidate_count = 0;
    
    ice_candidate_info_t *cand = &agent->local_candidates[agent->local_candidate_count++];
    snprintf(cand->foundation, sizeof(cand->foundation), "1");
    cand->priority = 2130706431;
    snprintf(cand->ip, sizeof(cand->ip), "127.0.0.1");
    cand->port = 9000;
    cand->type = ICE_CANDIDATE_HOST;
    
    for (int i = 0; i < agent->stun_server_count && agent->local_candidate_count < MAX_CANDIDATES; i++) {
        char server[256];
        uint16_t port = 3478;
        
        if (sscanf(agent->stun_servers[i], "stun:%255[^:]:%hu", server, &port) >= 1) {
            stun_address_t mapped;
            if (stun_send_request(server, port, &mapped) == 0) {
                cand = &agent->local_candidates[agent->local_candidate_count++];
                snprintf(cand->foundation, sizeof(cand->foundation), "%d", agent->local_candidate_count);
                cand->priority = 1694498815;
                snprintf(cand->ip, sizeof(cand->ip), "%s", mapped.host);
                cand->port = mapped.port;
                cand->type = ICE_CANDIDATE_SRFLX;
                snprintf(cand->related_address, sizeof(cand->related_address), "127.0.0.1");
                cand->related_port = 9000;
            }
        }
    }
    
    return agent->local_candidate_count;
}

int ice_agent_get_candidates(ice_agent_t *agent, ice_candidate_info_t *candidates, int max_count) {
    if (!agent || !candidates) return -1;
    
    int count = agent->local_candidate_count < max_count ? agent->local_candidate_count : max_count;
    memcpy(candidates, agent->local_candidates, count * sizeof(ice_candidate_info_t));
    
    return count;
}

int ice_agent_add_remote_candidate(ice_agent_t *agent, const ice_candidate_info_t *candidate) {
    if (!agent || !candidate || agent->remote_candidate_count >= MAX_CANDIDATES) return -1;
    
    memcpy(&agent->remote_candidates[agent->remote_candidate_count++], candidate, sizeof(ice_candidate_info_t));
    return 0;
}

int ice_agent_start_connectivity_checks(ice_agent_t *agent) {
    if (!agent) return -1;
    return 0;
}
