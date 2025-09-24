#include "solver.h"
#include "API.h"

// Chọn solver mặc định
Action solver() {
    return leftWallFollower();
}

// Ví dụ left-wall-follower (không thay đổi)
Action leftWallFollower() {
    if (API_wallFront()) {
        if (API_wallLeft()) {
            return RIGHT;
        }
        return LEFT;
    }
    return FORWARD;
}

// Chỗ để bạn implement floodfill sau này
Action floodFill() {
    return IDLE;
}

// Khởi tạo robot: lưu ý dùng enum Direction (NORTH/EAST/SOUTH/WEST)
Point robot = {0, 0, NORTH}; // bắt đầu tại (0,0) hướng North

// Quay trái: gọi API thực hiện động cơ, sau đó cập nhật hướng trong biến robot
void turnLeft() {
    API_turnLeft(); // gọi API điều khiển thật
    switch (robot.dir) {
        case NORTH: robot.dir = WEST;  break;
        case WEST:  robot.dir = SOUTH; break;
        case SOUTH: robot.dir = EAST;  break;
        case EAST:  robot.dir = NORTH; break;
    }
}

// Quay phải
void turnRight() {
    API_turnRight();
    switch (robot.dir) {
        case NORTH: robot.dir = EAST;  break;
        case EAST:  robot.dir = SOUTH; break;
        case SOUTH: robot.dir = WEST;  break;
        case WEST:  robot.dir = NORTH; break;
    }
}

// Di chuyển tiến 1 ô: gọi API thực thi, rồi cập nhật tọa độ robot
void moveForward() {
    API_moveForward(); // gọi API (không giả định trả về giá trị)
    // Cập nhật vị trí ảo sau khi đã di chuyển
    switch (robot.dir) {
        case NORTH: robot.y++; break;
        case EAST:  robot.x++; break;
        case SOUTH: robot.y--; break;
        case WEST:  robot.x--; break;
    }
}
