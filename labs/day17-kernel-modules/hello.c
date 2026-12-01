// SPDX-License-Identifier: GPL-2.0
#include <linux/init.h>
#include <linux/module.h>
#include <linux/sched.h>

static char *who = "kernel";
module_param(who, charp, 0444);
MODULE_PARM_DESC(who, "Who to greet");

static int __init hello_init(void)
{
	pr_info("hello: loaded, hello %s! (current pid=%d comm=%s)\n",
		who, current->pid, current->comm);
	return 0;
}

static void __exit hello_exit(void)
{
	pr_info("hello: unloaded, goodbye %s\n", who);
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Day 17: first kernel module");
