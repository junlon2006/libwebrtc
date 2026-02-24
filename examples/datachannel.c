#include "webrtc.h"
#include "webrtc_platform.h"
#include <stdio.h>
#include <string.h>

static void on_ice_candidate(webrtc_peer_connection_t *pc, 
                             const webrtc_ice_candidate_t *candidate, 
                             void *userdata) {
    printf("[ICE] Candidate: %s\n", candidate->candidate);
}

static void on_ice_connection_state_change(webrtc_peer_connection_t *pc, 
                                           int state, 
                                           void *userdata) {
    printf("[ICE] Connection State: %d\n", state);
}

static void on_data_channel(webrtc_peer_connection_t *pc, 
                           webrtc_data_channel_t *channel, 
                           void *userdata) {
    printf("[DataChannel] New channel created\n");
}

static void on_track(webrtc_peer_connection_t *pc, 
                    webrtc_media_stream_t *stream, 
                    void *userdata) {
    printf("[Track] New track added\n");
}

int main(void) {
    printf("=== WebRTC DataChannel Example ===\n\n");
    
    if (webrtc_init() != WEBRTC_OK) {
        printf("Failed to initialize WebRTC\n");
        return 1;
    }
    
    webrtc_config_t config = {0};
    const char *ice_servers[] = {
        "stun:stun.l.google.com:19302",
        "stun:stun1.l.google.com:19302"
    };
    config.ice_servers = (char**)ice_servers;
    config.ice_server_count = 2;
    
    webrtc_callbacks_t callbacks = {
        .on_ice_candidate = on_ice_candidate,
        .on_ice_connection_state_change = on_ice_connection_state_change,
        .on_data_channel = on_data_channel,
        .on_track = on_track
    };
    
    printf("[1] Creating peer connection...\n");
    webrtc_peer_connection_t *pc = webrtc_create_peer_connection(&config, &callbacks, NULL);
    if (!pc) {
        printf("Failed to create peer connection\n");
        webrtc_cleanup();
        return 1;
    }
    
    printf("[2] Creating data channel...\n");
    webrtc_data_channel_t *channel = webrtc_create_data_channel(pc, "test-channel");
    if (!channel) {
        printf("Failed to create data channel\n");
        webrtc_destroy_peer_connection(pc);
        webrtc_cleanup();
        return 1;
    }
    
    printf("[3] Creating offer...\n");
    webrtc_session_description_t *offer = NULL;
    if (webrtc_create_offer(pc, &offer) == WEBRTC_OK) {
        printf("\n--- SDP Offer ---\n%s\n--- End SDP ---\n\n", offer->sdp);
        
        printf("[4] Setting local description...\n");
        webrtc_set_local_description(pc, offer);
        webrtc_free_session_description(offer);
    }
    
    printf("[5] Sending data through channel...\n");
    const char *messages[] = {
        "Hello WebRTC!",
        "This is a test message",
        "DataChannel works!"
    };
    
    for (int i = 0; i < 3; i++) {
        printf("   Sending: %s\n", messages[i]);
        webrtc_data_channel_send(channel, (const uint8_t*)messages[i], strlen(messages[i]));
        webrtc_sleep_ms(100);
    }
    
    printf("\n[6] Cleaning up...\n");
    webrtc_data_channel_close(channel);
    webrtc_destroy_peer_connection(pc);
    webrtc_cleanup();
    
    printf("\n=== Example completed successfully ===\n");
    return 0;
}
