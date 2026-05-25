// fake_sensor.c — a minimal character device driver.
//
// This pretends to be a temperature sensor. It creates /dev/fake_temp.
// Reading that file returns a fake temperature value as ASCII text.
//
// Concepts demonstrated:
//   - Character device registration
//   - file_operations struct (the vtable for your device)
//   - copy_to_user  (safe kernel→userspace data transfer)
//   - Minor/major numbers
//
// Usage after insmod:
//   cat /dev/fake_temp         → prints e.g. "42.5 C\n"
//   dd if=/dev/fake_temp bs=32 count=1

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>           // file_operations, register_chrdev
#include <linux/uaccess.h>      // copy_to_user
#include <linux/random.h>       // get_random_u32

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Team Name");
MODULE_DESCRIPTION("Skeleton: fake temperature sensor character device");

#define DEVICE_NAME "fake_temp"
#define BUF_LEN     32

static int   major_number;
static char  message[BUF_LEN];
static int   message_len;

// --- file operations --------------------------------------------------

static int device_open(struct inode *inode, struct file *file)
{
    // Generate a fake temperature between 20 and 80 °C
    u32 raw = get_random_u32() % 60 + 20;
    message_len = snprintf(message, BUF_LEN, "%u C\n", raw);
    return 0;
}

static ssize_t device_read(struct file *filp,
                            char __user *buffer,
                            size_t length,
                            loff_t *offset)
{
    int bytes_to_copy;

    if (*offset >= message_len)
        return 0;   // EOF

    bytes_to_copy = min((int)(message_len - *offset), (int)length);

    // copy_to_user: NEVER use memcpy to userspace — the kernel enforces this.
    if (copy_to_user(buffer, message + *offset, bytes_to_copy))
        return -EFAULT;

    *offset += bytes_to_copy;
    return bytes_to_copy;
}

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open  = device_open,
    .read  = device_read,
    // write, ioctl etc. left as TODO for the team
};

// --- lifecycle --------------------------------------------------------

static int __init sensor_init(void)
{
    // Register with the kernel; it assigns a major number dynamically.
    major_number = register_chrdev(0, DEVICE_NAME, &fops);
    if (major_number < 0) {
        printk(KERN_ALERT "fake_sensor: failed to register, error %d\n", major_number);
        return major_number;
    }

    printk(KERN_INFO "fake_sensor: registered with major number %d\n", major_number);
    printk(KERN_INFO "fake_sensor: create the device with:\n");
    printk(KERN_INFO "  mknod /dev/%s c %d 0\n", DEVICE_NAME, major_number);
    return 0;
}

static void __exit sensor_exit(void)
{
    unregister_chrdev(major_number, DEVICE_NAME);
    printk(KERN_INFO "fake_sensor: unregistered\n");
}

module_init(sensor_init);
module_exit(sensor_exit);
