include ../../common.mk

all: bin/test_vec

bin/test_vec: test_vec.c vec.c vec.h | bin
	$(CC) $(CFLAGS) test_vec.c vec.c -o $@ $(LDFLAGS) $(LDLIBS)

bin:
	mkdir -p bin

test: bin/test_vec
	./bin/test_vec

# Valgrind can't run on ASan binaries, so rebuild without sanitizers first.
valgrind:
	$(MAKE) clean && $(MAKE) SAN=
	valgrind --leak-check=full --error-exitcode=1 ./bin/test_vec

clean:
	rm -rf bin

.PHONY: all test valgrind clean
