# Shared build settings for every user-space lab and project.
#
#   make                 -> debug build with AddressSanitizer + UBSan (default)
#   make SAN=thread      -> ThreadSanitizer (use for Day 11/12 race hunting)
#   make SAN=            -> no sanitizers (required for valgrind and for the malloc project)
#   make OPT=-O2         -> optimized build (use for benchmarks)

CC      ?= gcc
OPT     ?= -O0
SAN     ?= address,undefined

CFLAGS  += -std=c11 -D_GNU_SOURCE $(OPT) -g \
           -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wno-sign-conversion \
           -Wstrict-prototypes -Wmissing-prototypes
LDLIBS  += -lpthread

ifneq ($(strip $(SAN)),)
CFLAGS  += -fsanitize=$(SAN) -fno-omit-frame-pointer
LDFLAGS += -fsanitize=$(SAN)
endif
