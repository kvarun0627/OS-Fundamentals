/* Shared between the kernel module and user space. */
#ifndef RINGBUF_IOCTL_H
#define RINGBUF_IOCTL_H

#include <linux/ioctl.h>

#define RINGBUF_MAGIC 'r'

/* Discard all buffered data. */
#define RINGBUF_IOC_CLEAR _IO(RINGBUF_MAGIC, 0)
/* Number of bytes currently buffered. */
#define RINGBUF_IOC_GET_COUNT _IOR(RINGBUF_MAGIC, 1, unsigned long)
/* Buffer capacity in bytes. */
#define RINGBUF_IOC_GET_SIZE _IOR(RINGBUF_MAGIC, 2, unsigned long)
/* Stretch: resize the buffer (only allowed when empty). */
#define RINGBUF_IOC_RESIZE _IOW(RINGBUF_MAGIC, 3, unsigned long)

#endif
