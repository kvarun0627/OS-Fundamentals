TARGET := httpd
include ../project.mk

# Benchmark with an optimized, sanitizer-free build:  make bench
bench:
	$(MAKE) clean && $(MAKE) OPT=-O2 SAN=
	bash bench/run.sh

.PHONY: bench
