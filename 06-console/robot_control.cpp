#include "robot_terminal.hpp"

class Robot {
private:
    int row = 3;
    int column = 8;
public:
    void moveOneStep(int rowStep, int columnStep) {
        int nextRow = row + rowStep;
        // >>> 여기부터 작성
        // 현재 열에 열 방향을 더한다.
        int nextColumn = column;
        // <<< 여기까지 작성
        if (nextRow >= 0 && nextRow < ROBOT_ROWS &&
            nextColumn >= 0 && nextColumn < ROBOT_COLS) {
            row = nextRow;
            column = nextColumn;
        }
    }

    int getRow() const {
        return row;
    }

    int getColumn() const {
        return column;
    }
};

int main() {
    RobotTerminal terminal;
    if (!terminal.ready()) {
        return 1;
    }
    Robot robot;
    const char* controls = "WASD 한 칸 이동 | Q 종료";
    terminal.draw(robot.getRow(), robot.getColumn(), controls);

    while (true) {
        char key = terminal.readKey();
        if (key == 'q') {
            break;
        }

        if (key == 'w') {
            // >>> 여기부터 작성
            // W를 받으면 위로 한 칸 이동한다.
            // <<< 여기까지 작성
        } else if (key == 'a') {
            robot.moveOneStep(0, -1);
        } else if (key == 's') {
            // >>> 여기부터 작성
            // S를 받으면 아래로 한 칸 이동한다.
            // <<< 여기까지 작성
        } else if (key == 'd') {
            robot.moveOneStep(0, 1);
        } else {
            continue;
        }

        terminal.draw(robot.getRow(), robot.getColumn(), controls);
    }
    return 0;
}
