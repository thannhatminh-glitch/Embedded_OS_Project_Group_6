#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/gpio/consumer.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>  
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Group Smart Room");
MODULE_DESCRIPTION("PIR Sensor Interrupt Driver");

static int major_number;
static struct gpio_desc *pir_gpio;
static int irq_number;         
static int motion_status = 0;  


static irqreturn_t pir_irq_handler(int irq, void *dev_id) {

    int state = gpiod_get_value(pir_gpio);
    
    if (state == 1) {
        printk("Smart_Room: [NGAT] Phat hien chuyen dong! (Co nguoi)\n");
        motion_status = 1;
    } else {
        printk("Smart_Room: [NGAT] Khong gian an toan! (Het nguoi)\n");
        motion_status = 0;
    }
    
    return IRQ_HANDLED; 
}


static ssize_t pir_read(struct file *instance, char __user *user_buffer, size_t count, loff_t *offset) {
    char status_str[2];
    int len;


    len = snprintf(status_str, sizeof(status_str), "%d", motion_status);
    
    if (*offset > 0) return 0;

    if (copy_to_user(user_buffer, status_str, len)) {
        return -EFAULT;
    }
    *offset += len;
    return len;
}

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .read = pir_read
};


static int pir_probe(struct platform_device *pdev) {
    int ret;
    printk("Smart_Room: Bat dau cai dat Driver PIR...\n");


    major_number = register_chrdev(0, "pir_dev", &fops);
    printk("Smart_Room: PIR Driver dang ky voi Major = %d\n", major_number);


    pir_gpio = devm_gpiod_get(&pdev->dev, "pir", GPIOD_IN);
    if (IS_ERR(pir_gpio)) {
        printk("Smart_Room: Loi lay GPIO cho PIR!\n");
        return PTR_ERR(pir_gpio);
    }


    irq_number = gpiod_to_irq(pir_gpio);
    printk("Smart_Room: Chan PIR duoc cap IRQ so = %d\n", irq_number);


    ret = request_irq(irq_number, pir_irq_handler, 
                      IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING, 
                      "pir_interrupt", NULL);
    if (ret) {
        printk("Smart_Room: Loi dang ky Ngat IRQ!\n");
        unregister_chrdev(major_number, "pir_dev");
        return ret;
    }

    printk("Smart_Room: Driver PIR san sang hoat dong!\n");
    return 0;
}

static int pir_remove(struct platform_device *pdev) {
    free_irq(irq_number, NULL); 
    unregister_chrdev(major_number, "pir_dev");
    printk("Smart_Room: Da go Driver PIR.\n");
    return 0;
}

static const struct of_device_id pir_of_match[] = {
    { .compatible = "smartroom,pir", },
    { }
};
MODULE_DEVICE_TABLE(of, pir_of_match);

static struct platform_driver pir_platform_driver = {
    .probe = pir_probe,
    .remove = pir_remove,
    .driver = {
        .name = "smartroom_pir_driver",
        .of_match_table = pir_of_match,
    },
};

module_platform_driver(pir_platform_driver);

