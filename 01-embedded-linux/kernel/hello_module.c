// hello_module.c — the simplest possible Linux kernel module.
//
// Concepts demonstrated:
//   - module_init / module_exit lifecycle
//   - printk (kernel's printf — output goes to dmesg)
//   - MODULE_* macros (metadata the kernel reads)
//
// Build:   make
// Load:    insmod hello_module.ko
// Check:   dmesg | tail
// Unload:  rmmod hello_module

#include <linux/module.h>   // MODULE_* macros, module_init/exit
#include <linux/kernel.h>   // printk, KERN_INFO

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Team Name");
MODULE_DESCRIPTION("Skeleton: hello world kernel module");
MODULE_VERSION("0.1");

// Called when the module is loaded (insmod)
static int __init hello_init(void)
{
    // KERN_INFO sets the log level; you can also use pr_info()
    printk(KERN_INFO "Hello from kernel module!\n");
    printk(KERN_INFO "  -> module loaded into kernel space\n");
    return 0;   // non-zero = load failed
}

// Called when the module is removed (rmmod)
static void __exit hello_exit(void)
{
    printk(KERN_INFO "Goodbye from kernel module!\n");
}

module_init(hello_init);
module_exit(hello_exit);
