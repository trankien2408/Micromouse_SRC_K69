#pragma once
#include <stdbool.h>

// ====== SENSOR ======
bool API_wallFront();   // có tường phía trước không?
bool API_wallLeft();    // có tường bên trái không?
bool API_wallRight();   // có tường bên phải không?

// ====== MOVEMENT ======
void API_moveForward(); // tiến 1 ô
void API_turnLeft();    // quay trái 90 độ
void API_turnRight();   // quay phải 90 độ

// ====== DEBUG ======
void logMessage(const char *msg);
