#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>

#define I2C_DEV_PATH "/dev/i2c-3"
#define OLED_ADDR    0x3C

void oled_send_cmd(int fd, uint8_t cmd) {
    uint8_t buffer[2];
    buffer[0] = 0x00; 
    buffer[1] = cmd;
    write(fd, buffer, 2);
}

void oled_send_data(int fd, uint8_t data) {
    uint8_t buffer[2];
    buffer[0] = 0x40; 
    buffer[1] = data;
    write(fd, buffer, 2);
}

void oled_init(int fd) {
    oled_send_cmd(fd, 0xAE); 
    oled_send_cmd(fd, 0x20); 
    oled_send_cmd(fd, 0x00); 
    oled_send_cmd(fd, 0x8D); 
    oled_send_cmd(fd, 0x14);
    oled_send_cmd(fd, 0xAF); 
}

void oled_fill_pattern(int fd, uint8_t pattern1, uint8_t pattern2) {
    int i;
    oled_send_cmd(fd, 0x21); oled_send_cmd(fd, 0); oled_send_cmd(fd, 127);
    oled_send_cmd(fd, 0x22); oled_send_cmd(fd, 0); oled_send_cmd(fd, 7);

    for (i = 0; i < 512; i++) {
        oled_send_data(fd, pattern1);
        oled_send_data(fd, pattern2);
    }
}

int main() {
    int fd;

    fd = open(I2C_DEV_PATH, O_RDWR);
    if (fd < 0) {
        printf("Loi: Khong the mo cong %s\n", I2C_DEV_PATH);
        return -1;
    }

    if (ioctl(fd, I2C_SLAVE, OLED_ADDR) < 0) {
        printf("Loi: Khong the ket noi toi OLED!\n");
        close(fd);
        return -1;
    }

    printf("Dang khoi tao man hinh OLED...\n");
    oled_init(fd);

    printf("Dang hien thi hoa tiet soc caro...\n");
    oled_fill_pattern(fd, 0xAA, 0x55); 

    printf("Thanh cong! Hay nhin vao man hinh OLED.\n");
    
    close(fd);
    return 0;
}
