#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>

#include <stdint.h>

#define I2C_DEV_PATH     "/dev/i2c-3"
#define BH1750_ADDR      0x23

/* Các l?nh ði?u khi?n BH1750 */
#define BH1750_POWER_ON  0x01
#define BH1750_RESET     0x07
#define BH1750_CONTINUOUS_HIGH_RES_MODE 0x10

int main() {
    int fd;
    uint8_t buf[2];
    uint16_t lux_raw;
    float lux;


    fd = open(I2C_DEV_PATH, O_RDWR);
    if (fd < 0) {
        printf("Loi: Khong the mo cong %s\n", I2C_DEV_PATH);
        return -1;
    }


    if (ioctl(fd, I2C_SLAVE, BH1750_ADDR) < 0) {
        printf("Loi: Khong the ket noi toi dia chi thiet bi 0x%02x\n", BH1750_ADDR);
        close(fd);
        return -1;
    }


    buf[0] = BH1750_POWER_ON;
    write(fd, buf, 1);
    usleep(100000); 

    buf[0] = BH1750_CONTINUOUS_HIGH_RES_MODE;
    write(fd, buf, 1);
    usleep(180000); 

    printf("==========================================\n");
    printf("--- CHUONG TRINH ÐOC CAM BIEN ANH SSNG ---\n");
    printf("==========================================\n");
    printf("Ðang doc du lieu... (Bam Ctrl+C de thoat)\n\n");

    while(1) {

        if (read(fd, buf, 2) != 2) {
            printf("Loi: Khong the doc du lieu tu cam bien!\n");
        } else {

            lux_raw = (buf[0] << 8) | buf[1];

            lux = lux_raw / 1.2;

            printf("\rÐo sang hien tai: %.2f Lux          ", lux);
            fflush(stdout);
        }


        sleep(1);
    }

    close(fd);
    return 0;
}
