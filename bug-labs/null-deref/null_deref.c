#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init null_deref_init(void)
{
    int *ptr = NULL;

    pr_info("NULL-DEREF: module loaded\n");
    pr_info("NULL-DEREF: about to dereference NULL\n");

    *ptr = 42;

    return 0;
}

static void __exit null_deref_exit(void)
{
    pr_info("NULL-DEREF: module unloaded\n");
}

module_init(null_deref_init);
module_exit(null_deref_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("TechDhaba");
MODULE_DESCRIPTION("Intentional NULL pointer dereference");
