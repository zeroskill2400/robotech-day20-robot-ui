#include "robot_terminal.hpp"

int main() {
    RobotTerminal terminal;
    if (!terminal.ready()) {
        return 1;
    }
    int column = 8;
    const char* controls = "D 오른쪽 한 칸 | Q 종료";
    terminal.draw(3, column, controls);

    while (true) {
        char key = terminal.readKey();
        if (key == 'q') {
            break;
        }

        int step = 0;
        if (key == 'd') {
            step = 1;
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
