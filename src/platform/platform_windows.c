#include "webrtc_platform.h"

#ifdef WEBRTC_PLATFORM_WINDOWS

#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdlib.h>

#pragma comment(lib, "ws2_32.lib")

struct webrtc_thread {
    HANDLE handle;
};

static DWORD WINAPI thread_wrapper(LPVOID arg) {
    webrtc_thread_func_t *wrapper = (webrtc_thread_func_t*)arg;
    return (DWORD)(uintptr_t)wrapper(arg);
}

webrtc_thread_t* webrtc_thread_create(webrtc_thread_func_t func, void *arg) {
    webrtc_thread_t *thread = malloc(sizeof(webrtc_thread_t));
    if (!thread) return NULL;
    
    thread->handle = CreateThread(NULL, 0, thread_wrapper, arg, 0, NULL);
    if (!thread->handle) {
        free(thread);
        return NULL;
    }
    return thread;
}

int webrtc_thread_join(webrtc_thread_t *thread, void **retval) {
    if (!thread) return -1;
    WaitForSingleObject(thread->handle, INFINITE);
    if (retval) {
        DWORD code;
        GetExitCodeThread(thread->handle, &code);
        *retval = (void*)(uintptr_t)code;
    }
    return 0;
}

void webrtc_thread_destroy(webrtc_thread_t *thread) {
    if (thread) {
        CloseHandle(thread->handle);
        free(thread);
    }
}

struct webrtc_mutex {
    CRITICAL_SECTION cs;
};

webrtc_mutex_t* webrtc_mutex_create(void) {
    webrtc_mutex_t *mutex = malloc(sizeof(webrtc_mutex_t));
    if (!mutex) return NULL;
    InitializeCriticalSection(&mutex->cs);
    return mutex;
}

void webrtc_mutex_lock(webrtc_mutex_t *mutex) {
    if (mutex) EnterCriticalSection(&mutex->cs);
}

void webrtc_mutex_unlock(webrtc_mutex_t *mutex) {
    if (mutex) LeaveCriticalSection(&mutex->cs);
}

void webrtc_mutex_destroy(webrtc_mutex_t *mutex) {
    if (mutex) {
        DeleteCriticalSection(&mutex->cs);
        free(mutex);
    }
}

uint64_t webrtc_time_ms(void) {
    return GetTickCount64();
}

void webrtc_sleep_ms(uint32_t ms) {
    Sleep(ms);
}

struct webrtc_socket {
    SOCKET fd;
    webrtc_socket_type_t type;
};

static int winsock_initialized = 0;

static void ensure_winsock_init(void) {
    if (!winsock_initialized) {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);
        winsock_initialized = 1;
    }
}

webrtc_socket_t* webrtc_socket_create(webrtc_socket_type_t type) {
    ensure_winsock_init();
    
    webrtc_socket_t *sock = malloc(sizeof(webrtc_socket_t));
    if (!sock) return NULL;
    
    sock->type = type;
    sock->fd = socket(AF_INET, type == WEBRTC_SOCKET_UDP ? SOCK_DGRAM : SOCK_STREAM, 0);
    if (sock->fd == INVALID_SOCKET) {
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
    int slen = sizeof(saddr);
    int ret = recvfrom(sock->fd, buf, len, 0, (struct sockaddr*)&saddr, &slen);
    
    if (ret > 0 && addr && port) {
        inet_ntop(AF_INET, &saddr.sin_addr, addr, addr_len);
        *port = ntohs(saddr.sin_port);
    }
    return ret;
}

int webrtc_socket_set_nonblocking(webrtc_socket_t *sock, int enable) {
    if (!sock) return -1;
    u_long mode = enable ? 1 : 0;
    return ioctlsocket(sock->fd, FIONBIO, &mode);
}

void webrtc_socket_close(webrtc_socket_t *sock) {
    if (sock) {
        closesocket(sock->fd);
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
