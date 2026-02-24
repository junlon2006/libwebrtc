#include "webrtc_platform.h"

#if defined(WEBRTC_PLATFORM_LINUX) || defined(WEBRTC_PLATFORM_MACOS) || defined(WEBRTC_PLATFORM_FREEBSD)

#include <pthread.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct webrtc_thread {
    pthread_t handle;
};

webrtc_thread_t* webrtc_thread_create(webrtc_thread_func_t func, void *arg) {
    webrtc_thread_t *thread = malloc(sizeof(webrtc_thread_t));
    if (!thread) return NULL;
    
    if (pthread_create(&thread->handle, NULL, func, arg) != 0) {
        free(thread);
        return NULL;
    }
    return thread;
}

int webrtc_thread_join(webrtc_thread_t *thread, void **retval) {
    if (!thread) return -1;
    return pthread_join(thread->handle, retval);
}

void webrtc_thread_destroy(webrtc_thread_t *thread) {
    if (thread) free(thread);
}

struct webrtc_mutex {
    pthread_mutex_t handle;
};

webrtc_mutex_t* webrtc_mutex_create(void) {
    webrtc_mutex_t *mutex = malloc(sizeof(webrtc_mutex_t));
    if (!mutex) return NULL;
    
    if (pthread_mutex_init(&mutex->handle, NULL) != 0) {
        free(mutex);
        return NULL;
    }
    return mutex;
}

void webrtc_mutex_lock(webrtc_mutex_t *mutex) {
    if (mutex) pthread_mutex_lock(&mutex->handle);
}

void webrtc_mutex_unlock(webrtc_mutex_t *mutex) {
    if (mutex) pthread_mutex_unlock(&mutex->handle);
}

void webrtc_mutex_destroy(webrtc_mutex_t *mutex) {
    if (mutex) {
        pthread_mutex_destroy(&mutex->handle);
        free(mutex);
    }
}

uint64_t webrtc_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

void webrtc_sleep_ms(uint32_t ms) {
    usleep(ms * 1000);
}

struct webrtc_socket {
    int fd;
    webrtc_socket_type_t type;
};

webrtc_socket_t* webrtc_socket_create(webrtc_socket_type_t type) {
    webrtc_socket_t *sock = malloc(sizeof(webrtc_socket_t));
    if (!sock) return NULL;
    
    sock->type = type;
    sock->fd = socket(AF_INET, type == WEBRTC_SOCKET_UDP ? SOCK_DGRAM : SOCK_STREAM, 0);
    if (sock->fd < 0) {
        free(sock);
        return NULL;
    }
    return sock;
}

int webrtc_socket_bind(webrtc_socket_t *sock, const char *addr, uint16_t port) {
    if (!sock) return -1;
    
    struct sockaddr_in saddr;
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = addr ? inet_addr(addr) : INADDR_ANY;
    
    return bind(sock->fd, (struct sockaddr*)&saddr, sizeof(saddr));
}

int webrtc_socket_sendto(webrtc_socket_t *sock, const void *data, size_t len,
                         const char *addr, uint16_t port) {
    if (!sock) return -1;
    
    struct sockaddr_in saddr;
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = inet_addr(addr);
    
    return sendto(sock->fd, data, len, 0, (struct sockaddr*)&saddr, sizeof(saddr));
}

int webrtc_socket_recvfrom(webrtc_socket_t *sock, void *buf, size_t len,
                           char *addr, size_t addr_len, uint16_t *port) {
    if (!sock) return -1;
    
    struct sockaddr_in saddr;
    socklen_t slen = sizeof(saddr);
    int ret = recvfrom(sock->fd, buf, len, 0, (struct sockaddr*)&saddr, &slen);
    
    if (ret > 0 && addr && port) {
        inet_ntop(AF_INET, &saddr.sin_addr, addr, addr_len);
        *port = ntohs(saddr.sin_port);
    }
    return ret;
}

int webrtc_socket_set_nonblocking(webrtc_socket_t *sock, int enable) {
    if (!sock) return -1;
    
    int flags = fcntl(sock->fd, F_GETFL, 0);
    if (flags < 0) return -1;
    
    flags = enable ? (flags | O_NONBLOCK) : (flags & ~O_NONBLOCK);
    return fcntl(sock->fd, F_SETFL, flags);
}

void webrtc_socket_close(webrtc_socket_t *sock) {
    if (sock) {
        close(sock->fd);
        free(sock);
    }
}

void* webrtc_malloc(size_t size) {
    return malloc(size);
}

void* webrtc_calloc(size_t nmemb, size_t size) {
    return calloc(nmemb, size);
}

void* webrtc_realloc(void *ptr, size_t size) {
    return realloc(ptr, size);
}

void webrtc_free(void *ptr) {
    free(ptr);
}

#endif
