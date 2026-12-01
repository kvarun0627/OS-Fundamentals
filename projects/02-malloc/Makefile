# A malloc replacement can't be built with ASan (ASan replaces malloc itself),
# so sanitizers are off here. Use valgrind and your own heap checker instead.
SAN :=
include ../../common.mk

CFLAGS += -fPIC

all: bin/libmymalloc.so bin/test_malloc

bin/libmymalloc.so: src/mymalloc.c | bin
	$(CC) $(CFLAGS) -shared $< -o $@

# The test binary uses the system malloc unless LD_PRELOAD swaps in ours.
bin/test_malloc: tests/test_malloc.c | bin
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

bin:
	mkdir -p bin

test: all
	LD_PRELOAD=./bin/libmymalloc.so ./bin/test_malloc

# The real test: run real programs on your allocator.
preload-demo: bin/libmymalloc.so
	LD_PRELOAD=./bin/libmymalloc.so ls -la /
	LD_PRELOAD=./bin/libmymalloc.so python3 -c "print(sum(range(10**6)))"

clean:
	rm -rf bin

.PHONY: all test preload-demo clean
