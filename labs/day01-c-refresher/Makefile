include ../../common.mk

all: bin/test_vec bin/test_list

bin/test_vec: test_vec.c vec.c vec.h | bin
	$(CC) $(CFLAGS) test_vec.c vec.c -o $@ $(LDFLAGS) $(LDLIBS)

bin/test_list: test_list.c list.c list.h | bin
	$(CC) $(CFLAGS) test_list.c list.c -o $@ $(LDFLAGS) $(LDLIBS)

bin:
	mkdir -p bin

test: test-vec test-list

test-vec: bin/test_vec
	./bin/test_vec

test-list: bin/test_list
	./bin/test_list

# Valgrind can't run on ASan binaries, so rebuild without sanitizers first.
valgrind:
	$(MAKE) clean && $(MAKE) SAN=
	valgrind --leak-check=full --error-exitcode=1 ./bin/test_vec
	valgrind --leak-check=full --error-exitcode=1 ./bin/test_list

clean:
	rm -rf bin

.PHONY: all test test-vec test-list valgrind clean
