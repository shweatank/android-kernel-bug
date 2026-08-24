#include <linux/init.h>
#include <linux/kernel.h>

static int __init techdhaba_bug_init(void)
{
    int *ptr = NULL;

    pr_info("=================================\n");
    pr_info("TECHDHABA BUG LAB - VERSION 1\n");
    pr_info("BUGGY VERSION STARTED\n");
    pr_info("About to dereference NULL pointer\n");
    pr_info("=================================\n");

    /* INTENTIONAL BUG */
    *ptr = 42;

    return 0;
}

static void __exit techdhaba_bug_exit(void)
{
    pr_info("TECHDHABA BUG V1: exit\n");
}

module_init(techdhaba_bug_init);
module_exit(techdhaba_bug_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("TechDhaba Kernel Bug Lab V1 - NULL Dereference");
