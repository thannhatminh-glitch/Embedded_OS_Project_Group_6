#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd = open("/dev/oled_dev", O_WRONLY);
    if (fd < 0) {
        printf("Loi: Khong the mo /dev/oled_dev\n");
        return -1;
    }
    

    printf("Dang gui lenh in chu ON...\n");
    write(fd, "ON", 2);
    usleep(2000000); // Ch? 2 giây
    

    printf("Dang xoa man hinh...\n");
    write(fd, "  ", 2);
    

    printf("Dang in thu thong so...\n");
    write(fd, "123.4 Lux", 9);
    
    close(fd);
    printf("Hoan thanh!\n");
    return 0;
}
