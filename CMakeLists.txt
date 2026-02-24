cmake_minimum_required(VERSION 3.10)
project(libwebrtc C)

set(CMAKE_C_STANDARD 99)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SOURCES
    src/api/peer_connection.c
    src/net/stun.c
    src/transport/ice.c
    src/transport/sdp.c
    src/transport/dtls.c
    src/transport/srtp.c
    src/transport/sctp.c
)

if(WIN32)
    list(APPEND SOURCES src/platform/platform_windows.c)
elseif(UNIX)
    list(APPEND SOURCES src/platform/platform_posix.c)
endif()

add_library(webrtc STATIC ${SOURCES})

if(UNIX AND NOT APPLE)
    target_link_libraries(webrtc pthread rt)
elseif(APPLE)
    target_link_libraries(webrtc pthread)
elseif(WIN32)
    target_link_libraries(webrtc ws2_32)
endif()

add_executable(example_simple examples/simple.c)
target_link_libraries(example_simple webrtc)

add_executable(example_datachannel examples/datachannel.c)
target_link_libraries(example_datachannel webrtc)

add_executable(example_integration examples/integration_test.c)
target_link_libraries(example_integration webrtc)

install(TARGETS webrtc DESTINATION lib)
install(FILES 
    include/webrtc.h 
    include/webrtc_platform.h
    include/webrtc_ice.h
    include/webrtc_stun.h
    include/webrtc_sdp.h
    include/webrtc_dtls.h
    include/webrtc_srtp.h
    include/webrtc_sctp.h
    DESTINATION include)
