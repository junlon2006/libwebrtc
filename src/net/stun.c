#include "webrtc_stun.h"
#include "webrtc_platform.h"
#include <string.h>
#include <stdio.h>
#ifdef _WIN32
#include <winsock2.h>
#else
#include <arpa/inet.h>
#endif

static uint32_t crc32(const uint8_t *data, size_t len) {
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
        }
    }
    return ~crc;
}

int stun_create_binding_request(uint8_t *buf, size_t len, const uint8_t *transaction_id) {
    if (len < 20) return -1;
    
    stun_header_t *hdr = (stun_header_t*)buf;
    hdr->type = htons(STUN_BINDING_REQUEST);
    hdr->length = htons(0);
    hdr->magic_cookie = htonl(STUN_MAGIC_COOKIE);
    memcpy(hdr->transaction_id, transaction_id, 12);
    
    return 20;
}

int stun_parse_binding_response(const uint8_t *buf, size_t len, stun_address_t *addr) {
    if (len < 20) return -1;
    
    const stun_header_t *hdr = (const stun_header_t*)buf;
    if (ntohs(hdr->type) != STUN_BINDING_RESPONSE) return -1;
    if (ntohl(hdr->magic_cookie) != STUN_MAGIC_COOKIE) return -1;
    
    uint16_t msg_len = ntohs(hdr->length);
    const uint8_t *ptr = buf + 20;
    const uint8_t *end = buf + 20 + msg_len;
    
    while (ptr + 4 <= end) {
        uint16_t attr_type = ntohs(*(uint16_t*)ptr);
        uint16_t attr_len = ntohs(*(uint16_t*)(ptr + 2));
        ptr += 4;
        
        if (ptr + attr_len > end) break;
        
        if (attr_type == STUN_ATTR_XOR_MAPPED_ADDRESS && attr_len >= 8) {
            uint8_t family = ptr[1];
            uint16_t port = ntohs(*(uint16_t*)(ptr + 2)) ^ (STUN_MAGIC_COOKIE >> 16);
            
            if (family == 0x01) {
                uint32_t ip = ntohl(*(uint32_t*)(ptr + 4)) ^ STUN_MAGIC_COOKIE;
                snprintf(addr->host, sizeof(addr->host), "%d.%d.%d.%d",
                        (ip >> 24) & 0xFF, (ip >> 16) & 0xFF,
                        (ip >> 8) & 0xFF, ip & 0xFF);
                addr->port = port;
                return 0;
            }
        }
        
        ptr += (attr_len + 3) & ~3;
    }
    
    return -1;
}

int stun_send_request(const char *server, uint16_t port, stun_address_t *mapped_addr) {
    webrtc_socket_t *sock = webrtc_socket_create(WEBRTC_SOCKET_UDP);
    if (!sock) return -1;
    
    webrtc_socket_set_nonblocking(sock, 0);
    
    uint8_t transaction_id[12];
    uint64_t ts = webrtc_time_ms();
    memcpy(transaction_id, &ts, 8);
    memset(transaction_id + 8, 0, 4);
    
    uint8_t req[20];
    int req_len = stun_create_binding_request(req, sizeof(req), transaction_id);
    
    if (webrtc_socket_sendto(sock, req, req_len, server, port) < 0) {
        webrtc_socket_close(sock);
        return -1;
    }
    
    uint8_t resp[512];
    char recv_addr[64];
    uint16_t recv_port;
    int resp_len = webrtc_socket_recvfrom(sock, resp, sizeof(resp), recv_addr, sizeof(recv_addr), &recv_port);
    
    webrtc_socket_close(sock);
    
    if (resp_len < 20) return -1;
    
    return stun_parse_binding_response(resp, resp_len, mapped_addr);
}
