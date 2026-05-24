# Embedded OS Project – Smart Room

Hệ thống phòng thông minh chạy trên **BeagleBone Black** (Linux nhúng, Buildroot). Tự động bật/tắt đèn (qua relay) dựa trên cảm biến ánh sáng và chuyển động, hiển thị trạng thái lên màn hình OLED.

---

## Cấu trúc thư mục

```
Embedded_OS_Project/
├── dts/
│   └── smart_room_overlay.dts   # Device Tree Overlay cấu hình pinmux
├── drivers/
│   ├── gpio/
│   │   ├── relay_drv.c          # Kernel module điều khiển Relay (GPIO output)
│   │   └── pir_drv.c            # Kernel module đọc PIR sensor (GPIO interrupt)
│   └── i2c/
│       ├── bh1750_drv.c         # Kernel module đọc cảm biến ánh sáng BH1750 (I2C)
│       └── oled_drv.c           # Kernel module hiển thị OLED SSD1306 (I2C)
└── app/
    ├── smart_room_master.c      # Ứng dụng chính điều phối toàn bộ hệ thống
    ├── S99smartroom             # Init script tự khởi động khi boot
    └── test_*.c                 # Các chương trình test từng driver riêng lẻ
```

---

## Phần cứng

| Thiết bị | Giao tiếp | Chân / Địa chỉ |
|---|---|---|
| Relay | GPIO output | P8_15 (gpio1_15) |
| PIR sensor | GPIO input (interrupt) | P8_16 (gpio1_14) |
| BH1750 (ánh sáng) | I2C (software i2c-gpio) | SDA: P8_11, SCL: P8_12, addr `0x23` |
| OLED SSD1306 128×64 | I2C (software i2c-gpio) | addr `0x3C` |

---

## Kernel Drivers

Tất cả driver được viết dưới dạng **Linux Kernel Module** (`.ko`) và giao tiếp với user-space qua file `/dev/`.

- **relay_drv**: Platform driver, ghi `'1'`/`'0'` vào `/dev/relay_dev` để bật/tắt relay.
- **pir_drv**: Platform driver, đăng ký ngắt `RISING | FALLING`, đọc `/dev/pir_dev` trả về `'1'` (có người) hoặc `'0'`.
- **bh1750_drv**: Character device, đọc 2 byte raw từ `/dev/bh1750_dev`, tính lux = `(byte_high << 8 | byte_low) / 1.2`.
- **oled_drv**: Character device, nhận chuỗi ký tự qua `/dev/oled_dev`, render bằng font bitmap 5×8 tự định nghĩa.

---

## Ứng dụng chính (`smart_room_master`)

Vòng lặp 500ms thực hiện:

1. Đọc độ sáng từ BH1750, lọc trung bình 5 mẫu (moving average).
2. Đọc trạng thái PIR (debounce 3 lần liên tiếp).
3. Điều khiển relay theo logic:

```
IDLE → ON  : PIR phát hiện người  VÀ  lux < 30
ON   → IDLE: lux >= 150  HOẶC  không có người trong 300 giây
```

4. Cập nhật OLED hiển thị: độ sáng hiện tại, trạng thái relay (ON/OFF), thời gian chờ timeout còn lại.
5. Xử lý `SIGINT`/`SIGTERM` để tắt relay an toàn trước khi thoát.

---

## Build & Deploy

### Yêu cầu

- Buildroot 2023.02.9 đã build xong cho BeagleBone Black
- Toolchain: `arm-buildroot-linux-gnueabihf-`

### Build driver

```bash
cd drivers/gpio
make

cd drivers/i2c
make
```

### Build ứng dụng

```bash
arm-buildroot-linux-gnueabihf-gcc -o smart_room_master smart_room_master.c
```

### Triển khai lên board

```bash
# Copy file lên board (ví dụ qua scp)
scp drivers/gpio/*.ko drivers/i2c/*.ko root@<board_ip>:/lib/modules/
scp app/smart_room_master root@<board_ip>:/usr/bin/
scp app/S99smartroom root@<board_ip>:/etc/init.d/
```

### Chạy thủ công

```bash
# Nạp Device Tree Overlay
dtoverlay smart_room_overlay.dtbo

# Nạp kernel modules
insmod relay_drv.ko
insmod pir_drv.ko
insmod bh1750_drv.ko
insmod oled_drv.ko

# Tạo device node nếu cần
mknod /dev/relay_dev  c <major> 0
mknod /dev/pir_dev    c <major> 0
mknod /dev/bh1750_dev c <major> 0
mknod /dev/oled_dev   c <major> 0

# Chạy ứng dụng
./smart_room_master
```

Script `S99smartroom` thực hiện toàn bộ bước trên tự động khi board khởi động.

---

## Tham số cấu hình (trong `smart_room_master.c`)

| Macro | Mặc định | Ý nghĩa |
|---|---|---|
| `LUX_TURN_ON` | 40.0 lux | Ngưỡng bật đèn |
| `LUX_TURN_OFF` | 70.0 lux | Ngưỡng tắt đèn |
| `AUTO_OFF_TIMEOUT_S` | 120 s | Thời gian tự tắt nếu không có người |
| `LUX_AVG_SAMPLES` | 5 | Số mẫu lọc trung bình |
| `PIR_DEBOUNCE_COUNT` | 3 | Số lần đọc liên tiếp để xác nhận PIR |
| `LOOP_INTERVAL_MS` | 500 ms | Chu kỳ vòng lặp chính |

---
