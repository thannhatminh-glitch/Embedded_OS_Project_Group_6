#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd;
    char ch;

    fd = open("/dev/relay_dev", O_WRONLY);
    if (fd < 0) {
        printf("Loi: Khong the mo file /dev/relay_dev! Hay chac chan da load Driver va chay mknod.\n");
        return -1;
    }

    printf("==========================================\n");
    printf("--- CHUONG TRINH DIEU KHIEN RELAY ---\n");
    printf("==========================================\n");
    printf("Nhan '1' de BAT Relay, '0' de TAT Relay, 'q' de THOAT.\n");

    while(1) {
        printf("\nNhap lua chon cua ban: ");
        scanf(" %c", &ch);

        if (ch == 'q' || ch == 'Q') {
            break;
        }

        if (ch == '1' || ch == '0') {
            write(fd, &ch, 1);
            if (ch == '1') printf("-> Da gui lenh BAT den Driver.\n");
            if (ch == '0') printf("-> Da gui lenh TAT den Driver.\n");
        } else {
            printf("Ky tu khong hop le!\n");
        }
    }

    close(fd);
    printf("Da dong chuong trinh.\n");
    return 0;
}
