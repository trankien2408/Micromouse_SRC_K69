#include "API.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdio.h>

// ====== PIN CONFIG ======
// Cảm biến hồng ngoại (tùy chỉnh theo robot thật)
#define SENSOR_FRONT  GPIO_NUM_34
#define SENSOR_LEFT   GPIO_NUM_35
#define SENSOR_RIGHT  GPIO_NUM_32

#define MOTOR_LEFT1   GPIO_NUM_25
#define MOTOR_LEFT2   GPIO_NUM_26
#define MOTOR_RIGHT1  GPIO_NUM_27
#define MOTOR_RIGHT2  GPIO_NUM_14

// ====== INIT FUNCTION ======
static bool pins_initialized = false;
static void initPins() {
    if (pins_initialized) return;

    // Config input (sensors)
    gpio_config_t io_conf_in = {
        .pin_bit_mask = (1ULL<<SENSOR_FRONT) | (1ULL<<SENSOR_LEFT) | (1ULL<<SENSOR_RIGHT),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_in);

    // Config output (motors)
    gpio_config_t io_conf_out = {
        .pin_bit_mask = (1ULL<<MOTOR_LEFT1) | (1ULL<<MOTOR_LEFT2) | (1ULL<<MOTOR_RIGHT1) | (1ULL<<MOTOR_RIGHT2),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf_out);

    pins_initialized = true;
}

// ====== SENSOR FUNCTIONS ======
bool wallFront() {
    initPins();
    return gpio_get_level(SENSOR_FRONT); 
}

bool wallLeft() {
    initPins();
    return gpio_get_level(SENSOR_LEFT); 
}

bool wallRight() {
    initPins();
    return gpio_get_level(SENSOR_RIGHT); 
}

// ====== MOVEMENT FUNCTIONS ======
void moveForward() {
    initPins();
    // tiến tới
    gpio_set_level(MOTOR_LEFT1, 1);
    gpio_set_level(MOTOR_LEFT2, 0);
    gpio_set_level(MOTOR_RIGHT1, 1);
    gpio_set_level(MOTOR_RIGHT2, 0);

    vTaskDelay(500 / portTICK_PERIOD_MS); // giả định đi hết 1 ô mất 500ms

    // dừng
    gpio_set_level(MOTOR_LEFT1, 0);
    gpio_set_level(MOTOR_RIGHT1, 0);
}

void turnLeft() {
    initPins();
    // quay trái
    gpio_set_level(MOTOR_LEFT1, 0);
    gpio_set_level(MOTOR_LEFT2, 1);
    gpio_set_level(MOTOR_RIGHT1, 1);
    gpio_set_level(MOTOR_RIGHT2, 0);

    vTaskDelay(300 / portTICK_PERIOD_MS); // giả định quay 90° mất 300ms

    // dừng
    gpio_set_level(MOTOR_LEFT2, 0);
    gpio_set_level(MOTOR_RIGHT1, 0);
}

void turnRight() {
    initPins();
    // quay phải
    gpio_set_level(MOTOR_LEFT1, 1);
    gpio_set_level(MOTOR_LEFT2, 0);
    gpio_set_level(MOTOR_RIGHT1, 0);
    gpio_set_level(MOTOR_RIGHT2, 1);

    vTaskDelay(300 / portTICK_PERIOD_MS);

    // dừng
    gpio_set_level(MOTOR_LEFT1, 0);
    gpio_set_level(MOTOR_RIGHT2, 0);
}

// ====== DEBUG FUNCTION ======
void logMessage(const char *msg) {
    printf("%s\n", msg);
}
