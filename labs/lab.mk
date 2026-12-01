# Generic lab Makefile: every foo.c in the lab folder becomes bin/foo.
# Each lab's Makefile just does:  include ../lab.mk
include ../../common.mk

SRCS := $(wildcard *.c)
BINS := $(SRCS:%.c=bin/%)

all: $(BINS)

bin/%: %.c $(wildcard *.h) | bin
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) $(LDLIBS)

bin:
	mkdir -p bin

clean:
	rm -rf bin

.PHONY: all clean
