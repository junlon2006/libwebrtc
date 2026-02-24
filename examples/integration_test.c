#include "webrtc.h"
#include "webrtc_ice.h"
#include "webrtc_stun.h"
#include "webrtc_sdp.h"
#include "webrtc_dtls.h"
#include "webrtc_srtp.h"
#include "webrtc_sctp.h"
#include <stdio.h>
#include <string.h>

static void test_stun(void) {
    printf("\n=== Testing STUN ===\n");
    stun_address_t addr;
    if (stun_send_request("stun.l.google.com", 19302, &addr) == 0) {
        printf("Mapped address: %s:%u\n", addr.host, addr.port);
    } else {
        printf("STUN request failed\n");
    }
}

static void test_ice(void) {
    printf("\n=== Testing ICE ===\n");
    const char *servers[] = {"stun:stun.l.google.com:19302"};
    ice_agent_t *agent = ice_agent_create(servers, 1);
    
    int count = ice_agent_gather_candidates(agent);
    printf("Gathered %d candidates\n", count);
    
    ice_candidate_info_t candidates[16];
    count = ice_agent_get_candidates(agent, candidates, 16);
    
    for (int i = 0; i < count; i++) {
        const char *type = candidates[i].type == ICE_CANDIDATE_HOST ? "host" :
                          candidates[i].type == ICE_CANDIDATE_SRFLX ? "srflx" : "relay";
        printf("  Candidate %d: %s %s:%u (priority: %u)\n", 
               i, type, candidates[i].ip, candidates[i].port, candidates[i].priority);
    }
    
    ice_agent_destroy(agent);
}

static void test_sdp(void) {
    printf("\n=== Testing SDP ===\n");
    
    sdp_session_t session = {0};
    snprintf(session.origin, sizeof(session.origin), "- 123456 0 IN IP4 127.0.0.1");
    snprintf(session.session_name, sizeof(session.session_name), "WebRTC Session");
    
    sdp_add_media(&session, SDP_MEDIA_APPLICATION, 9);
    sdp_media_t *media = &session.media[0];
    sdp_add_ice_credentials(media, "test_ufrag", "test_password");
    sdp_add_fingerprint(media, "sha-256 AA:BB:CC:DD:EE:FF");
    snprintf(media->setup, sizeof(media->setup), "actpass");
    snprintf(media->mid, sizeof(media->mid), "0");
    
    char sdp_str[2048];
    sdp_generate(&session, sdp_str, sizeof(sdp_str));
    printf("Generated SDP:\n%s\n", sdp_str);
    
    sdp_session_t parsed;
    if (sdp_parse(sdp_str, &parsed) == 0) {
        printf("Parsed successfully: %d media sections\n", parsed.media_count);
        if (parsed.media_count > 0) {
            printf("  ICE ufrag: %s\n", parsed.media[0].ice_ufrag);
            printf("  ICE pwd: %s\n", parsed.media[0].ice_pwd);
        }
    }
}

static void test_dtls(void) {
    printf("\n=== Testing DTLS ===\n");
    
    dtls_context_t *ctx = dtls_context_create(DTLS_ROLE_CLIENT);
    
    char fingerprint[128];
    dtls_generate_fingerprint(ctx, fingerprint, sizeof(fingerprint));
    printf("Fingerprint: %s\n", fingerprint);
    
    uint8_t dummy_in[100] = {0};
    uint8_t dummy_out[100];
    size_t out_len = sizeof(dummy_out);
    
    dtls_handshake(ctx, dummy_in, sizeof(dummy_in), dummy_out, &out_len);
    printf("Handshake complete: %s\n", dtls_is_handshake_complete(ctx) ? "yes" : "no");
    
    dtls_context_destroy(ctx);
}

static void test_srtp(void) {
    printf("\n=== Testing SRTP ===\n");
    
    uint8_t key[16] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    srtp_context_t *ctx = srtp_context_create(key, sizeof(key));
    
    uint8_t rtp[128] = "RTP packet data";
    size_t len = 15;
    size_t max_len = sizeof(rtp);
    
    printf("Original length: %zu\n", len);
    srtp_protect(ctx, rtp, &len, max_len);
    printf("Protected length: %zu\n", len);
    
    srtp_unprotect(ctx, rtp, &len);
    printf("Unprotected length: %zu\n", len);
    printf("Data: %s\n", rtp);
    
    srtp_context_destroy(ctx);
}

static void test_sctp(void) {
    printf("\n=== Testing SCTP ===\n");
    
    sctp_context_t *ctx = sctp_context_create(5000, 5000);
    
    if (sctp_connect(ctx) == 0) {
        printf("SCTP connected\n");
        
        const char *msg = "Hello SCTP";
        sctp_send(ctx, 1, (const uint8_t*)msg, strlen(msg));
        printf("Sent: %s\n", msg);
    }
    
    sctp_context_destroy(ctx);
}

int main(void) {
    printf("=== WebRTC Integration Test ===\n");
    
    webrtc_init();
    
    test_stun();
    test_ice();
    test_sdp();
    test_dtls();
    test_srtp();
    test_sctp();
    
    webrtc_cleanup();
    
    printf("\n=== All tests completed ===\n");
    return 0;
}
