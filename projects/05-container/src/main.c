/*
 * minictr: a minimal container runtime.
 *
 *   sudo ./bin/minictr --rootfs ./rootfs [--hostname h] [--mem 64M] [--cpus 0.5] <cmd> [args...]
 *
 * Steps to implement (each is ~20-60 lines):
 *  1. clone() a child with CLONE_NEWPID | CLONE_NEWNS | CLONE_NEWUTS | CLONE_NEWIPC | SIGCHLD
 *     (allocate a stack for it with mmap).
 *  2. Child: sethostname(); make mounts private (mount(NULL, "/", NULL, MS_REC|MS_PRIVATE, NULL)).
 *  3. Child: bind-mount rootfs onto itself, pivot_root(rootfs, rootfs/.oldroot), chdir("/"),
 *     umount2("/.oldroot", MNT_DETACH), mount /proc.
 *  4. Parent: create /sys/fs/cgroup/minictr-<pid>/, write memory.max and cpu.max
 *     ("50000 100000" = 0.5 CPU), write the child pid into cgroup.procs.
 *  5. Sync parent/child with a pipe so the child execs only after the cgroup is set up.
 *  6. Child: execvp(cmd). Parent: waitpid, then rmdir the cgroup.
 *  Stretch: CLONE_NEWNET + veth pair; CLONE_NEWUSER (rootless); drop capabilities; seccomp.
 */
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct config {
    const char *rootfs;
    const char *hostname;
    const char *mem;  /* e.g. "64M" -> memory.max */
    const char *cpus; /* e.g. "0.5" -> cpu.max */
    char **argv;      /* command to run inside */
};

static void usage(const char *prog)
{
    fprintf(stderr,
            "usage: %s --rootfs DIR [--hostname NAME] [--mem SIZE] [--cpus N] CMD [ARGS...]\n",
            prog);
    exit(2);
}

int main(int argc, char **argv)
{
    struct config cfg = {.hostname = "container"};
    static const struct option opts[] = {
        {"rootfs", required_argument, NULL, 'r'}, {"hostname", required_argument, NULL, 'h'},
        {"mem", required_argument, NULL, 'm'},    {"cpus", required_argument, NULL, 'c'},
        {NULL, 0, NULL, 0},
    };

    int o;
    while ((o = getopt_long(argc, argv, "+r:h:m:c:", opts, NULL)) != -1) {
        switch (o) {
        case 'r':
            cfg.rootfs = optarg;
            break;
        case 'h':
            cfg.hostname = optarg;
            break;
        case 'm':
            cfg.mem = optarg;
            break;
        case 'c':
            cfg.cpus = optarg;
            break;
        default:
            usage(argv[0]);
        }
    }
    if (!cfg.rootfs || optind >= argc)
        usage(argv[0]);
    cfg.argv = &argv[optind];

    printf("minictr: rootfs=%s hostname=%s mem=%s cpus=%s cmd=%s\n", cfg.rootfs, cfg.hostname,
           cfg.mem ? cfg.mem : "unlimited", cfg.cpus ? cfg.cpus : "unlimited", cfg.argv[0]);

    /* TODO: steps 1-6 above */
    return 0;
}
