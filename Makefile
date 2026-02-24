CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS = -lpthread

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
    LDFLAGS += -lrt
endif

SRC = src/api/peer_connection.c \
      src/net/stun.c \
      src/transport/ice.c \
      src/transport/sdp.c \
      src/transport/dtls.c \
      src/transport/srtp.c \
      src/transport/sctp.c

ifeq ($(OS),Windows_NT)
    SRC += src/platform/platform_windows.c
    LDFLAGS = -lws2_32
else
    SRC += src/platform/platform_posix.c
endif

OBJ = $(SRC:.c=.o)

all: libwebrtc.a example_simple example_datachannel example_integration

libwebrtc.a: $(OBJ)
	ar rcs $@ $^

example_simple: examples/simple.c libwebrtc.a
	$(CC) $(CFLAGS) -o $@ $< libwebrtc.a $(LDFLAGS)

example_datachannel: examples/datachannel.c libwebrtc.a
	$(CC) $(CFLAGS) -o $@ $< libwebrtc.a $(LDFLAGS)

example_integration: examples/integration_test.c libwebrtc.a
	$(CC) $(CFLAGS) -o $@ $< libwebrtc.a $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) libwebrtc.a example_simple example_datachannel example_integration

.PHONY: all clean
