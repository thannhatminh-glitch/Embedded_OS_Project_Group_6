#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <signal.h>
#include <time.h>

#define LUX_TURN_ON         40.0f
#define LUX_TURN_OFF        70.0f
#define AUTO_OFF_TIMEOUT_S  120

static volatile sig_atomic_t g_running = 1;

void signal_handler(int sig) {
    (void)sig; g_running = 0;
}

static time_t get_time_s(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return ts.tv_sec;
}

int main() {
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    int fd_pir, fd_relay, fd_bh1750, fd_oled;
    char pir_buf[2];
    uint8_t lux_buf[2];
    char oled_str[32];
    
    float lux = 0.0;
    int current_relay_state = -1; 
    time_t last_motion_t = 0;

    fd_relay  = open("/dev/relay_dev", O_WRONLY);
    fd_bh1750 = open("/dev/bh1750_dev", O_RDONLY);
    fd_oled   = open("/dev/oled_dev", O_WRONLY);
    
    if (fd_relay < 0 || fd_bh1750 < 0 || fd_oled < 0) {
        printf("Loi: Khong mo duoc cac file /dev/...! Kiem tra lai lenh insmod.\n");
        return -1;
    }


    char relay_off = '0';
    char relay_on = '1';
    write(fd_relay, &relay_off, 1);
    current_relay_state = 0;

    system("clear");
    printf("He thong phong thong minh\n");
    printf("Ðang giam sat: Anh sang va chuyen dong...\n\n");


    while(g_running) {
        time_t now = get_time_s();
        

        if (read(fd_bh1750, lux_buf, 2) == 2) {
            lux = ((lux_buf[0] << 8) | lux_buf[1]) / 1.2f;
        }


        int motion_detected = 0;
        fd_pir = open("/dev/pir_dev", O_RDONLY | O_NONBLOCK);
        if (fd_pir >= 0) {
            if (read(fd_pir, pir_buf, 1) > 0 && pir_buf[0] == '1') {
                motion_detected = 1;
                last_motion_t = now;
            }
            close(fd_pir);
        }

        int idle_s = (int)(now - last_motion_t);

        // --- X? L? LOGIC RELAY ---
        if (current_relay_state == 0) {
            if (motion_detected == 1 && lux < LUX_TURN_ON) {
                write(fd_relay, &relay_on, 1);
                current_relay_state = 1;
            }
        } else {
            if (lux >= LUX_TURN_OFF || idle_s >= AUTO_OFF_TIMEOUT_S) {
                write(fd_relay, &relay_off, 1);
                current_relay_state = 0;
            }
        }


        if (current_relay_state == 1) {
            snprintf(oled_str, sizeof(oled_str), "%5.1f Lux ON ", lux);
        } else {
            snprintf(oled_str, sizeof(oled_str), "%5.1f Lux OFF", lux);
        }
        write(fd_oled, oled_str, strlen(oled_str));


        printf("\r[LIVE] Lux: %5.1f | PIR: %s | Relay: %s    ", 
               lux, (motion_detected ? "CO NGUOI" : "KHONG   "), (current_relay_state ? "ON " : "OFF"));
        fflush(stdout);

        usleep(500000); 
    }


    printf("\n\nDang tat he thong an toan...\n");
    write(fd_relay, &relay_off, 1);
    write(fd_oled, "   OFF   ", 9);
    
    close(fd_relay); close(fd_bh1750); close(fd_oled);
    return 0;
}
