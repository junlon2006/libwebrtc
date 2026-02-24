#include "webrtc.h"
#include "webrtc_platform.h"
#include "webrtc_ice.h"
#include "webrtc_sdp.h"
#include "webrtc_dtls.h"
#include "webrtc_srtp.h"
#include "webrtc_sctp.h"
#include <string.h>
#include <stdio.h>

struct webrtc_peer_connection {
    webrtc_config_t config;
    webrtc_callbacks_t callbacks;
    void *userdata;
    webrtc_mutex_t *mutex;
    int state;
    
    ice_agent_t *ice_agent;
    dtls_context_t *dtls;
    srtp_context_t *srtp;
    sctp_context_t *sctp;
    
    char local_ice_ufrag[64];
    char local_ice_pwd[64];
    char local_fingerprint[128];
};

struct webrtc_data_channel {
    webrtc_peer_connection_t *pc;
    char *label;
    int id;
    uint16_t stream_id;
};

static int g_initialized = 0;

int webrtc_init(void) {
    if (g_initialized) return WEBRTC_OK;
    g_initialized = 1;
    return WEBRTC_OK;
}

void webrtc_cleanup(void) {
    g_initialized = 0;
}

webrtc_peer_connection_t* webrtc_create_peer_connection(
    const webrtc_config_t *config,
    const webrtc_callbacks_t *callbacks,
    void *userdata) {
    
    if (!config || !callbacks) return NULL;
    
    webrtc_peer_connection_t *pc = webrtc_calloc(1, sizeof(webrtc_peer_connection_t));
    if (!pc) return NULL;
    
    pc->mutex = webrtc_mutex_create();
    if (!pc->mutex) {
        webrtc_free(pc);
        return NULL;
    }
    
    if (config->ice_server_count > 0) {
        pc->config.ice_servers = webrtc_calloc(config->ice_server_count, sizeof(char*));
        for (int i = 0; i < config->ice_server_count; i++) {
            size_t len = strlen(config->ice_servers[i]) + 1;
            pc->config.ice_servers[i] = webrtc_malloc(len);
            memcpy(pc->config.ice_servers[i], config->ice_servers[i], len);
        }
        pc->config.ice_server_count = config->ice_server_count;
    }
    
    memcpy(&pc->callbacks, callbacks, sizeof(webrtc_callbacks_t));
    pc->userdata = userdata;
    pc->state = 0;
    
    pc->ice_agent = ice_agent_create((const char**)config->ice_servers, config->ice_server_count);
    pc->dtls = dtls_context_create(DTLS_ROLE_CLIENT);
    
    uint64_t ts = webrtc_time_ms();
    snprintf(pc->local_ice_ufrag, sizeof(pc->local_ice_ufrag), "ufrag%llu", (unsigned long long)ts);
    snprintf(pc->local_ice_pwd, sizeof(pc->local_ice_pwd), "pwd%llu", (unsigned long long)(ts * 2));
    
    if (pc->dtls) {
        dtls_generate_fingerprint(pc->dtls, pc->local_fingerprint, sizeof(pc->local_fingerprint));
    }
    
    return pc;
}

void webrtc_destroy_peer_connection(webrtc_peer_connection_t *pc) {
    if (!pc) return;
    
    if (pc->sctp) sctp_context_destroy(pc->sctp);
    if (pc->srtp) srtp_context_destroy(pc->srtp);
    if (pc->dtls) dtls_context_destroy(pc->dtls);
    if (pc->ice_agent) ice_agent_destroy(pc->ice_agent);
    
    if (pc->config.ice_servers) {
        for (int i = 0; i < pc->config.ice_server_count; i++) {
            webrtc_free(pc->config.ice_servers[i]);
        }
        webrtc_free(pc->config.ice_servers);
    }
    
    if (pc->mutex) webrtc_mutex_destroy(pc->mutex);
    webrtc_free(pc);
}

int webrtc_create_offer(webrtc_peer_connection_t *pc, webrtc_session_description_t **desc) {
    if (!pc || !desc) return WEBRTC_ERROR_INVALID_PARAM;
    
    ice_agent_gather_candidates(pc->ice_agent);
    
    sdp_session_t session = {0};
    snprintf(session.origin, sizeof(session.origin), "- %llu 0 IN IP4 127.0.0.1", (unsigned long long)webrtc_time_ms());
    snprintf(session.session_name, sizeof(session.session_name), "-");
    
    sdp_add_media(&session, SDP_MEDIA_APPLICATION, 9);
    sdp_media_t *media = &session.media[0];
    snprintf(media->protocol, sizeof(media->protocol), "UDP/DTLS/SCTP");
    snprintf(media->mid, sizeof(media->mid), "0");
    
    sdp_add_ice_credentials(media, pc->local_ice_ufrag, pc->local_ice_pwd);
    sdp_add_fingerprint(media, pc->local_fingerprint);
    snprintf(media->setup, sizeof(media->setup), "actpass");
    
    *desc = webrtc_calloc(1, sizeof(webrtc_session_description_t));
    if (!*desc) return WEBRTC_ERROR_NO_MEMORY;
    
    (*desc)->type = WEBRTC_SDP_OFFER;
    (*desc)->sdp = webrtc_malloc(2048);
    sdp_generate(&session, (*desc)->sdp, 2048);
    
    return WEBRTC_OK;
}

int webrtc_create_answer(webrtc_peer_connection_t *pc, webrtc_session_description_t **desc) {
    if (!pc || !desc) return WEBRTC_ERROR_INVALID_PARAM;
    
    ice_agent_gather_candidates(pc->ice_agent);
    
    sdp_session_t session = {0};
    snprintf(session.origin, sizeof(session.origin), "- %llu 0 IN IP4 127.0.0.1", (unsigned long long)webrtc_time_ms());
    snprintf(session.session_name, sizeof(session.session_name), "-");
    
    sdp_add_media(&session, SDP_MEDIA_APPLICATION, 9);
    sdp_media_t *media = &session.media[0];
    snprintf(media->protocol, sizeof(media->protocol), "UDP/DTLS/SCTP");
    snprintf(media->mid, sizeof(media->mid), "0");
    
    sdp_add_ice_credentials(media, pc->local_ice_ufrag, pc->local_ice_pwd);
    sdp_add_fingerprint(media, pc->local_fingerprint);
    snprintf(media->setup, sizeof(media->setup), "active");
    
    *desc = webrtc_calloc(1, sizeof(webrtc_session_description_t));
    if (!*desc) return WEBRTC_ERROR_NO_MEMORY;
    
    (*desc)->type = WEBRTC_SDP_ANSWER;
    (*desc)->sdp = webrtc_malloc(2048);
    sdp_generate(&session, (*desc)->sdp, 2048);
    
    return WEBRTC_OK;
}

int webrtc_set_local_description(webrtc_peer_connection_t *pc, const webrtc_session_description_t *desc) {
    if (!pc || !desc) return WEBRTC_ERROR_INVALID_PARAM;
    return WEBRTC_OK;
}

int webrtc_set_remote_description(webrtc_peer_connection_t *pc, const webrtc_session_description_t *desc) {
    if (!pc || !desc) return WEBRTC_ERROR_INVALID_PARAM;
    
    sdp_session_t session;
    if (sdp_parse(desc->sdp, &session) != 0) {
        return WEBRTC_ERROR_INVALID_PARAM;
    }
    
    if (session.media_count > 0) {
        sdp_media_t *media = &session.media[0];
        
        if (strncmp(media->setup, "active", 6) == 0) {
            if (pc->dtls) dtls_context_destroy(pc->dtls);
            pc->dtls = dtls_context_create(DTLS_ROLE_SERVER);
        }
    }
    
    ice_agent_start_connectivity_checks(pc->ice_agent);
    
    return WEBRTC_OK;
}

int webrtc_add_ice_candidate(webrtc_peer_connection_t *pc, const webrtc_ice_candidate_t *candidate) {
    if (!pc || !candidate) return WEBRTC_ERROR_INVALID_PARAM;
    return WEBRTC_OK;
}

webrtc_data_channel_t* webrtc_create_data_channel(webrtc_peer_connection_t *pc, const char *label) {
    if (!pc || !label) return NULL;
    
    if (!pc->sctp) {
        pc->sctp = sctp_context_create(5000, 5000);
        sctp_connect(pc->sctp);
    }
    
    webrtc_data_channel_t *channel = webrtc_calloc(1, sizeof(webrtc_data_channel_t));
    if (!channel) return NULL;
    
    channel->pc = pc;
    size_t len = strlen(label) + 1;
    channel->label = webrtc_malloc(len);
    memcpy(channel->label, label, len);
    channel->id = 0;
    channel->stream_id = 1;
    
    return channel;
}

int webrtc_data_channel_send(webrtc_data_channel_t *channel, const uint8_t *data, size_t len) {
    if (!channel || !data) return WEBRTC_ERROR_INVALID_PARAM;
    
    webrtc_peer_connection_t *pc = channel->pc;
    if (!pc->sctp) return WEBRTC_ERROR;
    
    return sctp_send(pc->sctp, channel->stream_id, data, len);
}

void webrtc_data_channel_close(webrtc_data_channel_t *channel) {
    if (!channel) return;
    if (channel->label) webrtc_free(channel->label);
    webrtc_free(channel);
}

void webrtc_free_session_description(webrtc_session_description_t *desc) {
    if (!desc) return;
    if (desc->sdp) webrtc_free(desc->sdp);
    webrtc_free(desc);
}

void webrtc_free_ice_candidate(webrtc_ice_candidate_t *candidate) {
    if (!candidate) return;
    if (candidate->candidate) webrtc_free(candidate->candidate);
    if (candidate->sdp_mid) webrtc_free(candidate->sdp_mid);
    webrtc_free(candidate);
}
