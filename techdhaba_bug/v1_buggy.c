/*
 * TechDhaba Kernel Bug Lab - V3
 *
 * BUG TYPE: Use-After-Free
 *
 * WARNING:
 * This module intentionally contains a kernel memory bug.
 * Use only inside your QEMU kernel lab.
 */

#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>

struct techdhaba_data {
    int value;
};

static int __init techdhaba_bug_init(void)
{
    struct techdhaba_data *data;

    pr_info("=================================\n");
    pr_info("TECHDHABA KERNEL BUG LAB V3\n");
    pr_info("USE-AFTER-FREE BUG STARTED\n");
    pr_info("=================================\n");

    /*
     * Allocate memory from the kernel heap.
     */
    data = kmalloc(sizeof(*data), GFP_KERNEL);

    if (!data) {
        pr_err("TECHDHABA BUG V3: kmalloc failed\n");
        return -ENOMEM;
    }

    data->value = 100;

    pr_info("TECHDHABA BUG V3: value = %d\n", data->value);

    /*
     * Free the allocated memory.
     */
    kfree(data);

    /*
     * INTENTIONAL BUG:
     *
     * 'data' still contains the old address,
     * but the memory has already been freed.
     *
     * Dereferencing it is a use-after-free.
     */
    pr_info("TECHDHABA BUG V3: accessing freed memory...\n");

    pr_info("TECHDHABA BUG V3: value = %d\n", data->value);

    pr_info("=================================\n");
    pr_info("TECHDHABA BUG V3: BUG TRIGGERED\n");
    pr_info("=================================\n");

    return 0;
}

static void __exit techdhaba_bug_exit(void)
{
    pr_info("TECHDHABA BUG V3: exit\n");
}

module_init(techdhaba_bug_init);
module_exit(techdhaba_bug_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("TechDhaba");
MODULE_DESCRIPTION("Intentional Use-After-Free Kernel Bug - Version 2");
