#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>

int main() {
    int fd = open("/dev/bh1750_dev", O_RDONLY);
    if (fd < 0) {
        printf("Loi: Khong the mo /dev/bh1750_dev\n");
        return -1;
    }
    
    uint8_t buf[2];
    
    while(1) {
        if (read(fd, buf, 2) == 2) {
            float lux = ((buf[0] << 8) | buf[1]) / 1.2f;
            printf("Thanh cong! Do sang hien tai: %.1f Lux\r", lux);
            fflush(stdout);
        } else {
            printf("\nLoi doc du lieu tu Kernel!\n");
        }
        usleep(500000); 
    }
    
    close(fd);
    return 0;
}
