#include "robot_terminal.hpp"

int main() {
    RobotTerminal terminal;
    if (!terminal.ready()) {
        return 1;
    }
    int column = 8;
    const char* controls = "A 왼쪽 | D 오른쪽 | Q 종료";
    terminal.draw(3, column, controls);

    while (true) {
        char key = terminal.readKey();
        if (key == 'q') {
            break;
        }

        int step = 0;
        if (key == 'd') {
            step = 1;
        } else if (key == 'a') {
            // >>> 여기부터 작성
            // A를 누르면 왼쪽으로 한 칸 이동한다.
            // <<< 여기까지 작성
        } else {
            continue;
        }
        int nextColumn = column + step;
        if (nextColumn >= 0 && nextColumn < ROBOT_COLS) {
            column = nextColumn;
        }
        terminal.draw(3, column, controls);
    }
    return 0;
}
