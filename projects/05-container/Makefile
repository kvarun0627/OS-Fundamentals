TARGET := minictr
include ../project.mk

rootfs:
	bash scripts/fetch-rootfs.sh

# Running it needs root (namespaces, pivot_root, cgroups).
demo: all rootfs
	sudo ./bin/minictr --rootfs ./rootfs --hostname box --mem 64M --cpus 0.5 /bin/sh

.PHONY: rootfs demo
