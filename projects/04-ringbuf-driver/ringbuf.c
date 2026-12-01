// SPDX-License-Identifier: GPL-2.0
/*
 * ringbuf: a character device exposing a kernel ring buffer at /dev/ringbuf.
 *
 *   write() appends bytes; blocks when full (unless O_NONBLOCK -> -EAGAIN)
 *   read()  consumes bytes; blocks when empty (unless O_NONBLOCK -> -EAGAIN)
 *   ioctl() clear / get count / get size / resize
 *   poll()  (stretch) so user space can select/epoll on it
 *
 * Concurrency: one mutex protects the buffer; two wait queues for readers/writers.
 * Never call copy_to_user/copy_from_user while holding a spinlock (they may sleep);
 * a mutex is fine.
 */
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/wait.h>

#include "ringbuf_ioctl.h"

static unsigned long buf_size = 4096;
module_param(buf_size, ulong, 0444);
MODULE_PARM_DESC(buf_size, "Ring buffer capacity in bytes");

struct ringbuf {
	char *data;
	size_t size;  /* capacity */
	size_t head;  /* next write position */
	size_t tail;  /* next read position */
	size_t count; /* bytes stored */
	struct mutex lock;
	wait_queue_head_t readq;  /* readers wait here when empty */
	wait_queue_head_t writeq; /* writers wait here when full */
};

static struct ringbuf rb;

static ssize_t rb_read(struct file *filp, char __user *ubuf, size_t len, loff_t *off)
{
	/*
	 * TODO:
	 * 1. mutex_lock_interruptible(&rb.lock)
	 * 2. while (rb.count == 0): unlock; if O_NONBLOCK return -EAGAIN;
	 *    wait_event_interruptible(rb.readq, rb.count > 0) (return -ERESTARTSYS on signal); relock
	 * 3. copy min(len, count) bytes, handling the wrap-around (up to two copy_to_user calls)
	 * 4. advance tail, decrease count, unlock, wake_up_interruptible(&rb.writeq)
	 */
	return 0;
}

static ssize_t rb_write(struct file *filp, const char __user *ubuf, size_t len, loff_t *off)
{
	/* TODO: mirror image of rb_read using writeq / copy_from_user. */
	return -ENOSYS;
}

static long rb_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
{
	switch (cmd) {
	case RINGBUF_IOC_GET_SIZE:
		return put_user((unsigned long)rb.size, (unsigned long __user *)arg);
	case RINGBUF_IOC_CLEAR:
	case RINGBUF_IOC_GET_COUNT:
	case RINGBUF_IOC_RESIZE:
		/* TODO */
		return -ENOSYS;
	default:
		return -ENOTTY;
	}
}

static const struct file_operations rb_fops = {
	.owner = THIS_MODULE,
	.read = rb_read,
	.write = rb_write,
	.unlocked_ioctl = rb_ioctl,
	.llseek = noop_llseek,
	/* .poll = rb_poll,   stretch goal */
};

static struct miscdevice rb_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "ringbuf",
	.fops = &rb_fops,
	.mode = 0666,
};

static int __init rb_init(void)
{
	int ret;

	if (buf_size == 0)
		return -EINVAL;

	rb.data = kzalloc(buf_size, GFP_KERNEL);
	if (!rb.data)
		return -ENOMEM;
	rb.size = buf_size;
	mutex_init(&rb.lock);
	init_waitqueue_head(&rb.readq);
	init_waitqueue_head(&rb.writeq);

	ret = misc_register(&rb_dev);
	if (ret) {
		kfree(rb.data);
		return ret;
	}
	pr_info("ringbuf: /dev/%s ready, %zu bytes\n", rb_dev.name, rb.size);
	return 0;
}

static void __exit rb_exit(void)
{
	misc_deregister(&rb_dev);
	kfree(rb.data);
	pr_info("ringbuf: unloaded\n");
}

module_init(rb_init);
module_exit(rb_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Blocking ring-buffer character device");
