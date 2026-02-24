/**
 * @file webrtc_platform.h
 * @brief Platform abstraction layer for cross-platform support
 * 
 * Provides unified interface for threads, mutexes, sockets, time, and memory
 * across different operating systems (Linux, macOS, Windows, FreeBSD).
 */

#ifndef WEBRTC_PLATFORM_H
#define WEBRTC_PLATFORM_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Platform detection */
#if defined(_WIN32) || defined(_WIN64)
    #define WEBRTC_PLATFORM_WINDOWS
#elif defined(__linux__)
    #define WEBRTC_PLATFORM_LINUX
#elif defined(__APPLE__)
    #define WEBRTC_PLATFORM_MACOS
#elif defined(__FreeBSD__)
    #define WEBRTC_PLATFORM_FREEBSD
#else
    #define WEBRTC_PLATFORM_UNKNOWN
#endif

/* Thread API */

/** Opaque thread handle */
typedef struct webrtc_thread webrtc_thread_t;

/** Thread function signature */
typedef void* (*webrtc_thread_func_t)(void *arg);

/**
 * Create and start a new thread
 * @param func Thread function
 * @param arg Argument passed to thread function
 * @return Thread handle or NULL on failure
 */
webrtc_thread_t* webrtc_thread_create(webrtc_thread_func_t func, void *arg);

/**
 * Wait for thread to complete
 * @param thread Thread handle
 * @param retval Optional pointer to store thread return value
 * @return 0 on success, -1 on failure
 */
int webrtc_thread_join(webrtc_thread_t *thread, void **retval);

/**
 * Destroy thread handle (must be joined first)
 * @param thread Thread handle to destroy
 */
void webrtc_thread_destroy(webrtc_thread_t *thread);

/* Mutex API */

/** Opaque mutex handle */
typedef struct webrtc_mutex webrtc_mutex_t;

/**
 * Create a new mutex
 * @return Mutex handle or NULL on failure
 */
webrtc_mutex_t* webrtc_mutex_create(void);

/**
 * Lock mutex (blocking)
 * @param mutex Mutex handle
 */
void webrtc_mutex_lock(webrtc_mutex_t *mutex);

/**
 * Unlock mutex
 * @param mutex Mutex handle
 */
void webrtc_mutex_unlock(webrtc_mutex_t *mutex);

/**
 * Destroy mutex and free resources
 * @param mutex Mutex handle to destroy
 */
void webrtc_mutex_destroy(webrtc_mutex_t *mutex);

/* Time API */

/**
 * Get monotonic time in milliseconds
 * @return Time in milliseconds
 */
uint64_t webrtc_time_ms(void);

/**
 * Sleep for specified milliseconds
 * @param ms Milliseconds to sleep
 */
void webrtc_sleep_ms(uint32_t ms);

/* Socket API */

/** Opaque socket handle */
typedef struct webrtc_socket webrtc_socket_t;

/** Socket types */
typedef enum {
    WEBRTC_SOCKET_UDP,  /**< UDP socket */
    WEBRTC_SOCKET_TCP   /**< TCP socket */
} webrtc_socket_type_t;

/**
 * Create a new socket
 * @param type Socket type (UDP or TCP)
 * @return Socket handle or NULL on failure
 */
webrtc_socket_t* webrtc_socket_create(webrtc_socket_type_t type);

/**
 * Bind socket to address and port
 * @param sock Socket handle
 * @param addr IP address (NULL for INADDR_ANY)
 * @param port Port number
 * @return 0 on success, -1 on failure
 */
int webrtc_socket_bind(webrtc_socket_t *sock, const char *addr, uint16_t port);

/**
 * Send data to address (UDP)
 * @param sock Socket handle
 * @param data Data to send
 * @param len Data length
 * @param addr Destination IP address
 * @param port Destination port
 * @return Number of bytes sent, -1 on failure
 */
int webrtc_socket_sendto(webrtc_socket_t *sock, const void *data, size_t len, 
                         const char *addr, uint16_t port);

/**
 * Receive data from socket (UDP)
 * @param sock Socket handle
 * @param buf Buffer for received data
 * @param len Buffer length
 * @param addr Buffer for source IP address
 * @param addr_len Address buffer length
 * @param port Pointer to store source port
 * @return Number of bytes received, -1 on failure
 */
int webrtc_socket_recvfrom(webrtc_socket_t *sock, void *buf, size_t len,
                           char *addr, size_t addr_len, uint16_t *port);

/**
 * Set socket to non-blocking mode
 * @param sock Socket handle
 * @param enable 1 to enable non-blocking, 0 to disable
 * @return 0 on success, -1 on failure
 */
int webrtc_socket_set_nonblocking(webrtc_socket_t *sock, int enable);

/**
 * Close socket and free resources
 * @param sock Socket handle to close
 */
void webrtc_socket_close(webrtc_socket_t *sock);

/* Memory API */

/**
 * Allocate memory
 * @param size Number of bytes to allocate
 * @return Pointer to allocated memory or NULL on failure
 */
void* webrtc_malloc(size_t size);

/**
 * Allocate and zero-initialize memory
 * @param nmemb Number of elements
 * @param size Size of each element
 * @return Pointer to allocated memory or NULL on failure
 */
void* webrtc_calloc(size_t nmemb, size_t size);

/**
 * Reallocate memory
 * @param ptr Pointer to existing memory
 * @param size New size in bytes
 * @return Pointer to reallocated memory or NULL on failure
 */
void* webrtc_realloc(void *ptr, size_t size);

/**
 * Free allocated memory
 * @param ptr Pointer to memory to free
 */
void webrtc_free(void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* WEBRTC_PLATFORM_H */
