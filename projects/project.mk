# Generic project Makefile. In the project's Makefile set TARGET, then:
#   include ../project.mk
# All src/*.c are compiled into build/ and linked into bin/$(TARGET).
include ../../common.mk

SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:src/%.c=build/%.o)
BIN  := bin/$(TARGET)

all: $(BIN)

$(BIN): $(OBJS) | bin
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

bin build:
	mkdir -p $@

test: $(BIN)
	bash tests/run.sh

clean:
	rm -rf bin build

-include $(OBJS:.o=.d)

.PHONY: all test clean
