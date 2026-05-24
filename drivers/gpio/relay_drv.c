#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/gpio/consumer.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/of_device.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Group Smart Room");
MODULE_DESCRIPTION("Linux Kernel Module Character Driver for Relay");

static int major_number;
static struct gpio_desc *relay_gpio;


static int relay_open(struct inode *device_file, struct file *instance) {
    printk("Smart_Room: App da mo file device Relay!\n");
    return 0;
}


static int relay_close(struct inode *device_file, struct file *instance) {
    printk("Smart_Room: App da dong file device Relay!\n");
    return 0;
}


static ssize_t relay_write(struct file *instance, const char __user *user_buffer, size_t count, loff_t *offset) {
    char value;
    
    if (copy_from_user(&value, user_buffer, 1)) {
        return -EFAULT;
    }

    if (value == '1') {
        gpiod_set_value(relay_gpio, 1); 
        printk("Smart_Room: Relay ON\n");
    } else if (value == '0') {
        gpiod_set_value(relay_gpio, 0); 
        printk("Smart_Room: Relay OFF\n");
    }

    return count;
}


static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = relay_open,
    .release = relay_close,
    .write = relay_write
};


static int relay_probe(struct platform_device *pdev) {
    printk("Smart_Room: Thiet bi Relay da khop voi Device Tree!\n");
    

    major_number = register_chrdev(0, "relay_dev", &fops);
    if (major_number < 0) {
        printk("Smart_Room: Khong the dang ky Major Number!\n");
        return major_number;
    }
    printk("Smart_Room: Relay Driver dang ky thanh cong voi Major = %d\n", major_number);


    relay_gpio = devm_gpiod_get(&pdev->dev, "relay", GPIOD_OUT_LOW);
    if (IS_ERR(relay_gpio)) {
        printk("Smart_Room: Khong the lay cau hinh chan GPIO cho Relay!\n");
        unregister_chrdev(major_number, "relay_dev");
        return PTR_ERR(relay_gpio);
    }

    return 0;
}


static int relay_remove(struct platform_device *pdev) {
    gpiod_set_value(relay_gpio, 0);
    unregister_chrdev(major_number, "relay_dev");
    printk("Smart_Room: Da go Driver Relay khoi he thong!\n");
    return 0;
}


static const struct of_device_id relay_of_match[] = {
    { .compatible = "smartroom,relay", },
    { }
};
MODULE_DEVICE_TABLE(of, relay_of_match);

static struct platform_driver relay_platform_driver = {
    .probe = relay_probe,
    .remove = relay_remove,
    .driver = {
        .name = "smartroom_relay_driver",
        .of_match_table = relay_of_match,
    },
};

module_platform_driver(relay_platform_driver);
