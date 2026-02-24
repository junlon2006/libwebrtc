#include "webrtc.h"
#include <stdio.h>
#include <string.h>

static void on_ice_candidate(webrtc_peer_connection_t *pc, 
                             const webrtc_ice_candidate_t *candidate, 
                             void *userdata) {
    printf("ICE Candidate: %s\n", candidate->candidate);
}

static void on_ice_connection_state_change(webrtc_peer_connection_t *pc, 
                                           int state, 
                                           void *userdata) {
    printf("ICE Connection State: %d\n", state);
}

static void on_data_channel(webrtc_peer_connection_t *pc, 
                           webrtc_data_channel_t *channel, 
                           void *userdata) {
    printf("Data Channel Created\n");
}

static void on_track(webrtc_peer_connection_t *pc, 
                    webrtc_media_stream_t *stream, 
                    void *userdata) {
    printf("Track Added\n");
}

int main(void) {
    webrtc_init();
    
    webrtc_config_t config = {0};
    const char *ice_servers[] = {"stun:stun.l.google.com:19302"};
    config.ice_servers = (char**)ice_servers;
    config.ice_server_count = 1;
    
    webrtc_callbacks_t callbacks = {
        .on_ice_candidate = on_ice_candidate,
        .on_ice_connection_state_change = on_ice_connection_state_change,
        .on_data_channel = on_data_channel,
        .on_track = on_track
    };
    
    webrtc_peer_connection_t *pc = webrtc_create_peer_connection(&config, &callbacks, NULL);
    if (!pc) {
        printf("Failed to create peer connection\n");
        return 1;
    }
    
    webrtc_data_channel_t *channel = webrtc_create_data_channel(pc, "test");
    if (!channel) {
        printf("Failed to create data channel\n");
        webrtc_destroy_peer_connection(pc);
        return 1;
    }
    
    webrtc_session_description_t *offer = NULL;
    if (webrtc_create_offer(pc, &offer) == WEBRTC_OK) {
        printf("Offer SDP:\n%s\n", offer->sdp);
        webrtc_set_local_description(pc, offer);
        webrtc_free_session_description(offer);
    }
    
    const char *msg = "Hello WebRTC";
    webrtc_data_channel_send(channel, (const uint8_t*)msg, strlen(msg));
    
    webrtc_data_channel_close(channel);
    webrtc_destroy_peer_connection(pc);
    webrtc_cleanup();
    
    printf("WebRTC example completed\n");
    return 0;
}
