#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd;
    char buffer[2];

    printf("==========================================\n");
    printf("--- CHUONG TRINH ÐOC CAM BIEN PIR ---\n");
    printf("==========================================\n");
    printf("Ðang giám sát chuyen dong... (Bam Ctrl+C de thoat)\n\n");

    while(1) {

        fd = open("/dev/pir_dev", O_RDONLY);
        if (fd >= 0) {
            if (read(fd, buffer, 1) > 0) {
                if (buffer[0] == '1') {
                    printf("\r[CANH BÁO] Phát hien có nguoi trong phong!   ");
                } else {
                    printf("\r[AN TOÀN] Không gian trong.                  ");
                }
                fflush(stdout); 
            }
            close(fd); 
        }
        

        usleep(500000); 
    }
    return 0;
}
