#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/jiffies.h>
#include <linux/sched.h>
#include <linux/uaccess.h>

MODULE_LICENSE("Dual BSD/GPL");

#define MSG_SZ 96

static unsigned long open_jiffies;
static char message_buffer[MSG_SZ];
static size_t message_len;
static bool message_ready;

static int lab8_open(struct inode *inode, struct file *file)
{
    open_jiffies = jiffies;
    message_ready = false;
    message_len = 0;
    return 0;
}

static int lab8_release(struct inode *inode, struct file *file)
{
    return 0;
}

static ssize_t lab8_read(struct file *file, char __user *buf, size_t count, loff_t *ppos)
{
    if (!message_ready)
    {
        unsigned long elapsed = jiffies - open_jiffies;
        message_len = scnprintf(message_buffer, MSG_SZ, "Elapsed time: %u ms\nPID: %d\n", jiffies_to_msecs(elapsed), current->pid);
        message_ready = true;
    }
    if (*ppos < 0 || *ppos >= message_len)
    {
        return 0;
    }

    size_t left = message_len - *ppos;
    count = count>left? left:count;

    if (copy_to_user(buf, message_buffer + *ppos, count))
    {
        return -EFAULT;
    }
    *ppos = *ppos + count;
    return count;
}

static const struct file_operations lab8_fops = {
    .owner = THIS_MODULE,
    .open = lab8_open,
    .read = lab8_read,
    .release = lab8_release,
};

static struct miscdevice lab8_dev = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "lab8",
    .fops = &lab8_fops,
    .mode = 0777,
};

static int lab8_init(void)
{
    int ret = misc_register(&lab8_dev);
    if (ret)
    {
        printk(KERN_ALERT "lab8: misc_register failed %d\n", ret);
        return ret;
    }
    printk(KERN_ALERT "lab8: registered, minor %d\n", lab8_dev.minor);
    return 0;
}

static void lab8_exit(void)
{
    misc_deregister(&lab8_dev);
    printk(KERN_ALERT "lab8: unregistered\n");
}

module_init(lab8_init);
module_exit(lab8_exit);
