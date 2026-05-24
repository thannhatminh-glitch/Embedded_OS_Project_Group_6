#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/delay.h>

#define DEVICE_NAME "bh1750_dev"
#define CLASS_NAME  "bh1750_class"
#define I2C_BUS     3      
#define BH1750_ADDR 0x23   

static int majorNumber;
static struct class* bh1750Class  = NULL;
static struct device* bh1750Device = NULL;
static struct cdev bh1750_cdev;

static struct i2c_adapter *bh1750_adapter = NULL;

static int bh1750_write_cmd(unsigned char cmd) {
    struct i2c_msg msg;
    msg.addr  = BH1750_ADDR;
    msg.flags = 0; 
    msg.len   = 1;
    msg.buf   = &cmd;
    return i2c_transfer(bh1750_adapter, &msg, 1);
}


static int bh1750_read_data(char *buf) {
    struct i2c_msg msg;
    msg.addr  = BH1750_ADDR;
    msg.flags = I2C_M_RD; 
    msg.len   = 2;
    msg.buf   = buf;
    return i2c_transfer(bh1750_adapter, &msg, 1);
}

static int dev_open(struct inode *inodep, struct file *filep) {
    if (!bh1750_adapter) return -EFAULT;

    bh1750_write_cmd(0x01);
    msleep(20);
    bh1750_write_cmd(0x10);
    msleep(180);
    
    return 0;
}

static ssize_t dev_read(struct file *filep, char *buffer, size_t len, loff_t *offset) {
    char buf[2];
    
    if (len < 2) return -EINVAL;
    if (!bh1750_adapter) return -EFAULT;


    if (bh1750_read_data(buf) >= 0) {
        if (copy_to_user(buffer, buf, 2) != 0) return -EFAULT;
        return 2; 
    }
    return -EFAULT;
}

static int dev_release(struct inode *inodep, struct file *filep) {
    return 0;
}

static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = dev_open,
    .read    = dev_read,
    .release = dev_release,
};

static int __init bh1750_init(void) {
    dev_t dev_num;

    bh1750_adapter = i2c_get_adapter(I2C_BUS);
    if (!bh1750_adapter) {
        printk(KERN_ERR "BH1750: Khong tim thay I2C Bus %d\n", I2C_BUS);
        return -ENODEV;
    }


    alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);
    majorNumber = MAJOR(dev_num);
    bh1750Class = class_create(THIS_MODULE, CLASS_NAME);
    bh1750Device = device_create(bh1750Class, NULL, dev_num, NULL, DEVICE_NAME);
    
    cdev_init(&bh1750_cdev, &fops);
    cdev_add(&bh1750_cdev, dev_num, 1);

    printk(KERN_INFO "BH1750: Driver nap thanh cong! Major = %d\n", majorNumber);
    return 0;
}

static void __exit bh1750_exit(void) {
    dev_t dev_num = MKDEV(majorNumber, 0);
    
    cdev_del(&bh1750_cdev);
    device_destroy(bh1750Class, dev_num);
    class_destroy(bh1750Class);
    unregister_chrdev_region(dev_num, 1);
    
    if (bh1750_adapter) i2c_put_adapter(bh1750_adapter);
    printk(KERN_INFO "BH1750: Da go Driver ra khoi Kernel\n");
}

module_init(bh1750_init);
module_exit(bh1750_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Duy Cuong");
