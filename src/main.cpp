#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "API.h"
#include "solver.h"

// Khai báo GPIO cho sensor & motor (tùy chỉnh theo phần cứng thật)
#define SENSOR_FRONT 34
#define SENSOR_LEFT  35
#define SENSOR_RIGHT 32

#define MOTOR_LEFT1  25
#define MOTOR_LEFT2  26
#define MOTOR_RIGHT1 27
#define MOTOR_RIGHT2 14

// Hàm khởi tạo GPIO
static void init_pins() {
    // Sensor (input)
    gpio_config_t io_conf_in = {
        .pin_bit_mask = (1ULL<<SENSOR_FRONT) | (1ULL<<SENSOR_LEFT) | (1ULL<<SENSOR_RIGHT),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en =GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_in);

    // Motor (output)
    gpio_config_t io_conf_out = {
        .pin_bit_mask = (1ULL<<MOTOR_LEFT1) | (1ULL<<MOTOR_LEFT2) | (1ULL<<MOTOR_RIGHT1) | (1ULL<<MOTOR_RIGHT2),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en =GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_out);
}

// Hàm chính của ESP-IDF
void app_main(void) {
    init_pins();

    // Thông báo start
    logMessage("Micromouse ESP32 (ESP-IDF) start!");

    // Gọi thuật toán floodfill để giải mê cung
    solveMaze();

    // Sau khi giải xong thì treo chương trình
    while (1) {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
