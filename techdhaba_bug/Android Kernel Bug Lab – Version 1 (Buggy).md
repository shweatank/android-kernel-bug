# Android Kernel Bug Lab – Version 1 (Buggy)

## Objective

This lab adds an intentional NULL pointer dereference directly into the Android/Linux kernel source tree.

Version 1 is intentionally buggy.

The objective is:

1. Add the bug to the kernel source.
2. Enable the kernel configuration.
3. Build the ARM64 kernel.
4. Boot it using QEMU.
5. Observe and analyze the kernel crash.

---

# 1. Directory Structure

The new driver is located here:

```text
android-kernel-bug/
├── kernel/
│   └── common/
│       └── drivers/
│           ├── Makefile
│           ├── Kconfig
│           └── techdhaba_bug/
│               ├── Makefile
│               ├── Kconfig
│               └── v1_buggy.c
│
├── out/
├── rootfs/
└── docs/
    └── ANDROID_KERNEL_BUG_V1.md
```

---

# 2. Create the Bug Directory

```bash
cd ~/android-kernel-bug/kernel/common/drivers

mkdir -p techdhaba_bug

cd techdhaba_bug
```

Verify:

```bash
pwd
```

Expected:

```text
/home/mirafra/android-kernel-bug/kernel/common/drivers/techdhaba_bug
```

---

# 3. Create the Intentional Bug

Create:

```bash
nano v1_buggy.c
```

Add:

```c
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>

static int __init techdhaba_bug_init(void)
{
    int *ptr = NULL;

    pr_info("=================================\n");
    pr_info("TECHDHABA KERNEL BUG LAB V1\n");
    pr_info("BUGGY VERSION STARTED\n");
    pr_info("About to dereference NULL pointer\n");
    pr_info("=================================\n");

    /*
     * INTENTIONAL BUG
     *
     * ptr points to address 0x0.
     * The following write generates
     * a NULL pointer dereference.
     */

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
MODULE_AUTHOR("TechDhaba");
MODULE_DESCRIPTION("Intentional NULL Pointer Dereference - Version 1");
```

Save:

```text
CTRL + O
ENTER
CTRL + X
```

---

# 4. Create the Driver Makefile

Create:

```bash
nano Makefile
```

Add:

```makefile
obj-$(CONFIG_TECHDHABA_BUGGY_DRIVER) += v1_buggy.o
```

This means:

```text
CONFIG_TECHDHABA_BUGGY_DRIVER=y
              |
              v
Compile v1_buggy.c
              |
              v
Link it into the kernel
```

---

# 5. Create the Driver Kconfig

Create:

```bash
nano Kconfig
```

Add:

```text
config TECHDHABA_BUGGY_DRIVER
    bool "TechDhaba Kernel Bug Lab Version 1"
    help
      Enable an intentionally buggy driver.

      This driver intentionally dereferences
      a NULL pointer during initialization.

      WARNING:
      Enabling this option will intentionally
      trigger a kernel crash.
```

---

# 6. Register the Driver Directory

Go back to:

```bash
cd ..
```

You should now be in:

```text
kernel/common/drivers
```

Open the parent Makefile:

```bash
nano Makefile
```

Add this line:

```makefile
obj-y += techdhaba_bug/
```

This tells the kernel build system to visit our directory.

---

# 7. Register the Kconfig

Open:

```bash
nano Kconfig
```

Add:

```text
source "drivers/techdhaba_bug/Kconfig"
```

The configuration hierarchy becomes:

```text
drivers/Kconfig
       |
       v
drivers/techdhaba_bug/Kconfig
       |
       v
CONFIG_TECHDHABA_BUGGY_DRIVER
```

---

# 8. Configure the Kernel

Go to the repository root:

```bash
cd ~/android-kernel-bug
```

Generate the ARM64 kernel configuration:

```bash
make -C kernel/common \
    O=$HOME/android-kernel-bug/out \
    ARCH=arm64 \
    gki_defconfig
```

Now enable the buggy driver:

```bash
nano ~/android-kernel-bug/out/.config
```

Add:

```text
CONFIG_TECHDHABA_BUGGY_DRIVER=y
```

Then synchronize the configuration:

```bash
make -C ~/android-kernel-bug/kernel/common \
    O=$HOME/android-kernel-bug/out \
    ARCH=arm64 \
    olddefconfig
```

Verify:

```bash
grep TECHDHABA ~/android-kernel-bug/out/.config
```

Expected:

```text
CONFIG_TECHDHABA_BUGGY_DRIVER=y
```

---

# 9. Build the Kernel

Build the ARM64 kernel:

```bash
make -C ~/android-kernel-bug/kernel/common \
    O=$HOME/android-kernel-bug/out \
    ARCH=arm64 \
    CROSS_COMPILE=aarch64-linux-gnu- \
    -j$(nproc)
```

After the build completes, verify the kernel image:

```bash
ls -lh ~/android-kernel-bug/out/arch/arm64/boot/Image
```

Expected output will show the generated ARM64 kernel `Image`.

---

# 10. Verify the Initramfs

The QEMU boot requires an ARM64-compatible root filesystem.

Check:

```bash
ls -lh ~/android-kernel-bug/rootfs/initramfs.cpio.gz
```

If the file exists, it can be passed to QEMU using `-initrd`.

---

# 11. Launch the Kernel with QEMU

Run:

```bash
qemu-system-aarch64 \
    -M virt \
    -cpu cortex-a72 \
    -smp 4 \
    -m 2G \
    -kernel ~/android-kernel-bug/out/arch/arm64/boot/Image \
    -initrd ~/android-kernel-bug/rootfs/initramfs.cpio.gz \
    -append "console=ttyAMA0 earlycon" \
    -nographic
```

Explanation:

```text
-M virt
    Creates a generic ARM virtual machine.

-cpu cortex-a72
    Selects an ARM Cortex-A72 CPU.

-smp 4
    Creates 4 virtual CPUs.

-m 2G
    Allocates 2 GB RAM.

-kernel
    Loads the ARM64 Linux kernel Image.

-initrd
    Loads the compressed initramfs.

-append
    Passes kernel boot parameters.

console=ttyAMA0
    Sends the kernel console to the ARM PL011 UART.

earlycon
    Enables early boot console output.

-nographic
    Runs QEMU directly in the terminal.
```

---

# 12. Expected Execution Flow

During boot:

```text
QEMU starts
    |
    v
ARM64 virtual machine starts
    |
    v
Linux kernel boots
    |
    v
Kernel initializes built-in drivers
    |
    v
techdhaba_bug_init()
    |
    v
int *ptr = NULL
    |
    v
*ptr = 42
    |
    v
Write to address 0x0
    |
    v
ARM64 data abort
    |
    v
Linux kernel Oops
```

You should first see:

```text
TECHDHABA KERNEL BUG LAB V1
BUGGY VERSION STARTED
About to dereference NULL pointer
```

After that, the kernel should report a NULL pointer dereference or ARM64 data abort.

The exact addresses and exception text will depend on the compiler and kernel configuration.

---

# 13. Capture the Crash

You can save the QEMU output:

```bash
qemu-system-aarch64 \
    -M virt \
    -cpu cortex-a72 \
    -smp 4 \
    -m 2G \
    -kernel ~/android-kernel-bug/out/arch/arm64/boot/Image \
    -initrd ~/android-kernel-bug/rootfs/initramfs.cpio.gz \
    -append "console=ttyAMA0 earlycon" \
    -nographic \
    2>&1 | tee kernel_bug_v1.log
```

After the crash:

```bash
grep -i "TECHDHABA\|Unable to handle\|Call trace\|Oops" kernel_bug_v1.log
```

---

# 14. Root Cause

The bug is:

```c
int *ptr = NULL;
```

The pointer contains:

```text
ptr = 0x0000000000000000
```

Then:

```c
*ptr = 42;
```

The CPU attempts:

```text
Store value 42
        |
        v
Virtual address 0x0
        |
        v
Address is invalid
        |
        v
ARM64 exception
        |
        v
Linux kernel Oops
```

---

# Version 1 Result

Version 1 is successful when:

- The kernel builds successfully.
- QEMU starts successfully.
- The kernel reaches `techdhaba_bug_init()`.
- The TechDhaba V1 messages appear.
- The intentional NULL pointer dereference generates a kernel fault.

Do not add Version 2 yet.

Version 2 will use the same lab concept but replace the unsafe NULL pointer access with a valid memory allocation and error checking. This allows a direct comparison:

```text
VERSION 1                     VERSION 2

ptr = NULL                    ptr = kmalloc(...)

*ptr = 42                     Check ptr

CRASH                         *ptr = 42

                              kfree(ptr)

Kernel Oops                   Successful boot
```