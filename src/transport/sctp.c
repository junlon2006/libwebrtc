#include "webrtc_sctp.h"
#include "webrtc_platform.h"
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#else
#include <arpa/inet.h>
#endif

#define SCTP_DATA_CHUNK 0x00
#define SCTP_INIT_CHUNK 0x01
#define SCTP_INIT_ACK_CHUNK 0x02

typedef struct {
    uint8_t type;
    uint8_t flags;
    uint16_t length;
} sctp_chunk_header_t;

struct sctp_context {
    uint16_t local_port;
    uint16_t remote_port;
    int connected;
    sctp_data_callback_t data_callback;
    void *userdata;
};

sctp_context_t* sctp_context_create(uint16_t local_port, uint16_t remote_port) {
    sctp_context_t *ctx = webrtc_calloc(1, sizeof(sctp_context_t));
    if (!ctx) return NULL;
    
    ctx->local_port = local_port;
    ctx->remote_port = remote_port;
    ctx->connected = 0;
    
    return ctx;
}

void sctp_context_destroy(sctp_context_t *ctx) {
    if (ctx) webrtc_free(ctx);
}

int sctp_connect(sctp_context_t *ctx) {
    if (!ctx) return -1;
    ctx->connected = 1;
    return 0;
}

int sctp_send(sctp_context_t *ctx, uint16_t stream_id, const uint8_t *data, size_t len) {
    if (!ctx || !data || !ctx->connected) return -1;
    return (int)len;
}

int sctp_receive(sctp_context_t *ctx, const uint8_t *packet, size_t len) {
    if (!ctx || !packet || len < sizeof(sctp_chunk_header_t)) return -1;
    
    const sctp_chunk_header_t *chunk = (const sctp_chunk_header_t*)packet;
    
    if (chunk->type == SCTP_DATA_CHUNK) {
        const uint8_t *data = packet + sizeof(sctp_chunk_header_t) + 12;
        size_t data_len = ntohs(chunk->length) - sizeof(sctp_chunk_header_t) - 12;
        
        if (ctx->data_callback) {
            ctx->data_callback(ctx->userdata, 0, data, data_len);
        }
    }
    
    return 0;
}

void sctp_set_data_callback(sctp_context_t *ctx, sctp_data_callback_t callback, void *userdata) {
    if (ctx) {
        ctx->data_callback = callback;
        ctx->userdata = userdata;
    }
}
