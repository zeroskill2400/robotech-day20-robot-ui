#include "robot_terminal.hpp"

int main() {
    Robot robot;
    RobotTerminal terminal;
    if (!terminal.ready()) {
        return 1;
    }

    terminal.draw(robot.getRow(), robot.getColumn(), "종료: Q");
    while (true) {
        char key = terminal.readKey();
        if (key == 'q') {
            break;
        }

        if (key == 'd') {
            robot.moveOneStep(0, 1);
        } else if (key == 'a') {
            // >>> 여기부터 작성
            // A를 눌렀을 때 왼쪽으로 한 칸
            // <<< 여기까지 작성
        } else if (key == 'w') {
            // >>> 여기부터 작성
            // W를 눌렀을 때 위로 한 칸
            // <<< 여기까지 작성
        } else if (key == 's') {
            // >>> 여기부터 작성
            // S를 눌렀을 때 아래로 한 칸
            // <<< 여기까지 작성
        }

        terminal.draw(robot.getRow(), robot.getColumn(), "종료: Q");
    }
    return 0;
}
