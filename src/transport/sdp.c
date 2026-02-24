#include "webrtc_sdp.h"
#include "webrtc_platform.h"
#include <string.h>
#include <stdio.h>

static char* skip_whitespace(char *str) {
    while (*str == ' ' || *str == '\t') str++;
    return str;
}

int sdp_parse(const char *sdp_str, sdp_session_t *session) {
    if (!sdp_str || !session) return -1;
    
    memset(session, 0, sizeof(sdp_session_t));
    
    char *sdp_copy = webrtc_malloc(strlen(sdp_str) + 1);
    strcpy(sdp_copy, sdp_str);
    
    char *line = strtok(sdp_copy, "\r\n");
    sdp_media_t *current_media = NULL;
    
    while (line) {
        char type = line[0];
        if (line[1] != '=') {
            line = strtok(NULL, "\r\n");
            continue;
        }
        
        char *value = skip_whitespace(line + 2);
        
        switch (type) {
            case 'o':
                snprintf(session->origin, sizeof(session->origin), "%s", value);
                break;
            case 's':
                snprintf(session->session_name, sizeof(session->session_name), "%s", value);
                break;
            case 'm':
                if (session->media_count < 8) {
                    current_media = &session->media[session->media_count++];
                    char media_type[32];
                    sscanf(value, "%s %hu %s", media_type, &current_media->port, current_media->protocol);
                    
                    if (strcmp(media_type, "audio") == 0) current_media->type = SDP_MEDIA_AUDIO;
                    else if (strcmp(media_type, "video") == 0) current_media->type = SDP_MEDIA_VIDEO;
                    else if (strcmp(media_type, "application") == 0) current_media->type = SDP_MEDIA_APPLICATION;
                }
                break;
            case 'a':
                if (current_media) {
                    if (strncmp(value, "ice-ufrag:", 10) == 0) {
                        snprintf(current_media->ice_ufrag, sizeof(current_media->ice_ufrag), "%s", value + 10);
                    } else if (strncmp(value, "ice-pwd:", 8) == 0) {
                        snprintf(current_media->ice_pwd, sizeof(current_media->ice_pwd), "%s", value + 8);
                    } else if (strncmp(value, "fingerprint:", 12) == 0) {
                        snprintf(current_media->fingerprint, sizeof(current_media->fingerprint), "%s", value + 12);
                    } else if (strncmp(value, "setup:", 6) == 0) {
                        snprintf(current_media->setup, sizeof(current_media->setup), "%s", value + 6);
                    } else if (strncmp(value, "mid:", 4) == 0) {
                        snprintf(current_media->mid, sizeof(current_media->mid), "%s", value + 4);
                    }
                }
                break;
        }
        
        line = strtok(NULL, "\r\n");
    }
    
    webrtc_free(sdp_copy);
    return 0;
}

int sdp_generate(const sdp_session_t *session, char *buf, size_t len) {
    if (!session || !buf) return -1;
    
    int offset = 0;
    offset += snprintf(buf + offset, len - offset, "v=0\r\n");
    offset += snprintf(buf + offset, len - offset, "o=%s\r\n", 
                      session->origin[0] ? session->origin : "- 0 0 IN IP4 127.0.0.1");
    offset += snprintf(buf + offset, len - offset, "s=%s\r\n", 
                      session->session_name[0] ? session->session_name : "-");
    offset += snprintf(buf + offset, len - offset, "t=0 0\r\n");
    
    for (int i = 0; i < session->media_count; i++) {
        const sdp_media_t *m = &session->media[i];
        const char *media_type = m->type == SDP_MEDIA_AUDIO ? "audio" : 
                                 m->type == SDP_MEDIA_VIDEO ? "video" : "application";
        
        offset += snprintf(buf + offset, len - offset, "m=%s %u %s 0\r\n", 
                          media_type, m->port, m->protocol[0] ? m->protocol : "UDP/TLS/RTP/SAVPF");
        offset += snprintf(buf + offset, len - offset, "c=IN IP4 0.0.0.0\r\n");
        
        if (m->ice_ufrag[0]) {
            offset += snprintf(buf + offset, len - offset, "a=ice-ufrag:%s\r\n", m->ice_ufrag);
        }
        if (m->ice_pwd[0]) {
            offset += snprintf(buf + offset, len - offset, "a=ice-pwd:%s\r\n", m->ice_pwd);
        }
        if (m->fingerprint[0]) {
            offset += snprintf(buf + offset, len - offset, "a=fingerprint:%s\r\n", m->fingerprint);
        }
        if (m->setup[0]) {
            offset += snprintf(buf + offset, len - offset, "a=setup:%s\r\n", m->setup);
        }
        if (m->mid[0]) {
            offset += snprintf(buf + offset, len - offset, "a=mid:%s\r\n", m->mid);
        }
    }
    
    return offset;
}

int sdp_add_media(sdp_session_t *session, sdp_media_type_t type, uint16_t port) {
    if (!session || session->media_count >= 8) return -1;
    
    sdp_media_t *media = &session->media[session->media_count++];
    memset(media, 0, sizeof(sdp_media_t));
    media->type = type;
    media->port = port;
    snprintf(media->protocol, sizeof(media->protocol), "UDP/TLS/RTP/SAVPF");
    
    return 0;
}

int sdp_add_ice_credentials(sdp_media_t *media, const char *ufrag, const char *pwd) {
    if (!media || !ufrag || !pwd) return -1;
    
    snprintf(media->ice_ufrag, sizeof(media->ice_ufrag), "%s", ufrag);
    snprintf(media->ice_pwd, sizeof(media->ice_pwd), "%s", pwd);
    
    return 0;
}

int sdp_add_fingerprint(sdp_media_t *media, const char *fingerprint) {
    if (!media || !fingerprint) return -1;
    
    snprintf(media->fingerprint, sizeof(media->fingerprint), "%s", fingerprint);
    
    return 0;
}
