#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/delay.h>

#define DEVICE_NAME "oled_dev"
#define CLASS_NAME  "oled_class"
#define I2C_BUS     3
#define OLED_ADDR   0x3C

static int majorNumber;
static struct class* oledClass  = NULL;
static struct device* oledDevice = NULL;
static struct cdev oled_cdev;
static struct i2c_adapter *oled_adapter = NULL;


static const uint8_t font_mini[18][5] = {
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, {0x00, 0x42, 0x7F, 0x40, 0x00}, 
    {0x42, 0x61, 0x51, 0x49, 0x46}, {0x21, 0x41, 0x45, 0x4B, 0x31}, 
    {0x18, 0x14, 0x12, 0x7F, 0x10}, {0x27, 0x45, 0x45, 0x45, 0x39}, 
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, {0x01, 0x71, 0x09, 0x05, 0x03}, 
    {0x36, 0x49, 0x49, 0x49, 0x36}, {0x06, 0x49, 0x49, 0x29, 0x1E}, 
    {0x00, 0x00, 0x00, 0x00, 0x00}, {0x7F, 0x40, 0x40, 0x40, 0x40}, 
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, {0x63, 0x14, 0x08, 0x14, 0x63}, 
    {0x00, 0x60, 0x60, 0x00, 0x00}, {0x3E, 0x41, 0x41, 0x41, 0x3E}, 
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, {0x7F, 0x09, 0x09, 0x09, 0x01}
};


static int oled_send(uint8_t control_byte, uint8_t data) {
    uint8_t buf[2] = {control_byte, data};
    struct i2c_msg msg;
    msg.addr  = OLED_ADDR;
    msg.flags = 0;
    msg.len   = 2;
    msg.buf   = buf;
    return i2c_transfer(oled_adapter, &msg, 1);
}

static void oled_send_cmd(uint8_t cmd) { oled_send(0x00, cmd); }
static void oled_send_data(uint8_t data) { oled_send(0x40, data); }


static void oled_set_cursor(uint8_t row, uint8_t col) {
    oled_send_cmd(0xB0 + row);
    oled_send_cmd(0x00 | (col & 0x0F));
    oled_send_cmd(0x10 | ((col >> 4) & 0x0F));
}

static void oled_clear(void) {
    int page, col;
    for (page = 0; page < 8; page++) {
        oled_set_cursor(page, 0);
        for (col = 0; col < 128; col++) oled_send_data(0x00);
    }
}


static int dev_open(struct inode *inodep, struct file *filep) {
    if (!oled_adapter) return -EFAULT;
    
    oled_send_cmd(0xAE); oled_send_cmd(0x20); oled_send_cmd(0x02);
    oled_send_cmd(0xA1); oled_send_cmd(0xC8);
    oled_send_cmd(0x8D); oled_send_cmd(0x14); oled_send_cmd(0xAF);
    
    oled_clear();
    return 0;
}


static ssize_t dev_write(struct file *filep, const char *buffer, size_t len, loff_t *offset) {
    char str[32];
    int i, j;
    
    if (len > 31) len = 31;
    if (copy_from_user(str, buffer, len)) return -EFAULT;
    str[len] = '\0'; 


    oled_set_cursor(3, 30);

    for (i = 0; i < len; i++) {
        char c = str[i];
        int idx = 10; 
        
        if (c >= '0' && c <= '9') idx = c - '0';
        else if (c == ' ') idx = 10; else if (c == 'L') idx = 11;
        else if (c == 'u') idx = 12; else if (c == 'x') idx = 13;
        else if (c == '.') idx = 14; else if (c == 'O') idx = 15;
        else if (c == 'N') idx = 16; else if (c == 'F') idx = 17;

        for (j = 0; j < 5; j++) oled_send_data(font_mini[idx][j]);
        oled_send_data(0x00); 
    }
    return len;
}

static int dev_release(struct inode *inodep, struct file *filep) { return 0; }

static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = dev_open,
    .write   = dev_write,
    .release = dev_release,
};

static int __init oled_init(void) {
    dev_t dev_num;
    oled_adapter = i2c_get_adapter(I2C_BUS);
    if (!oled_adapter) return -ENODEV;

    alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);
    majorNumber = MAJOR(dev_num);
    oledClass = class_create(THIS_MODULE, CLASS_NAME);
    oledDevice = device_create(oledClass, NULL, dev_num, NULL, DEVICE_NAME);
    
    cdev_init(&oled_cdev, &fops);
    cdev_add(&oled_cdev, dev_num, 1);

    printk(KERN_INFO "OLED: Driver nap thanh cong! Major = %d\n", majorNumber);
    return 0;
}

static void __exit oled_exit(void) {
    dev_t dev_num = MKDEV(majorNumber, 0);
    cdev_del(&oled_cdev);
    device_destroy(oledClass, dev_num);
    class_destroy(oledClass);
    unregister_chrdev_region(dev_num, 1);
    if (oled_adapter) i2c_put_adapter(oled_adapter);
    printk(KERN_INFO "OLED: Da go Driver khoi Kernel\n");
}

module_init(oled_init); module_exit(oled_exit);
MODULE_LICENSE("GPL"); MODULE_AUTHOR("Duy Cuong");
