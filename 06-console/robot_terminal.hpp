#ifndef ROBOT_TERMINAL_HPP
#define ROBOT_TERMINAL_HPP

#include <iostream>
#include <string>
#include <termios.h>
#include <unistd.h>

constexpr int ROBOT_ROWS = 7;
constexpr int ROBOT_COLS = 17;

class RobotTerminal {
    termios saved{};
    bool active = false;
    int previousRow = -1;
    int previousColumn = -1;
    const char* robotMark = "R>";

public:
    RobotTerminal() {
        if (isatty(STDOUT_FILENO) && tcgetattr(STDIN_FILENO, &saved) == 0) {
            termios settings = saved;
            settings.c_lflag &= ~(ICANON | ECHO | ISIG);
            settings.c_cc[VMIN] = 1;
            settings.c_cc[VTIME] = 0;
            active = tcsetattr(STDIN_FILENO, TCSANOW, &settings) == 0;
        }
        if (active) {
            std::cout << "\033[2J\033[?25l" << std::flush;
        } else {
            std::cerr << "VS Code의 터미널에서 실행하세요.\n";
        }
    }

    RobotTerminal(const RobotTerminal&) = delete;
    RobotTerminal& operator=(const RobotTerminal&) = delete;

    ~RobotTerminal() {
        if (active) {
            tcsetattr(STDIN_FILENO, TCSANOW, &saved);
            std::cout << "\033[?25h" << std::endl;
        }
    }

    bool ready() const {
        return active;
    }

    char readKey() const {
        char key;
        while (read(STDIN_FILENO, &key, 1) == 1) {
            if (key >= 'A' && key <= 'Z') {
                key += 'a' - 'A';
            }
            if (key == 'q' || key == '\x03' || key == '\x04') {
                return 'q';
            }
            if (key == 'w' || key == 'a' || key == 's' || key == 'd') {
                return key;
            }
        }
        return 'q';
    }

    void draw(int row, int column, const char* controls) {
        const bool moved = previousRow >= 0 && (previousRow != row || previousColumn != column);
        if (moved) {
            if (row < previousRow) {
                robotMark = "^R";
            } else if (row > previousRow) {
                robotMark = "vR";
            } else if (column < previousColumn) {
                robotMark = "<R";
            } else {
                robotMark = "R>";
            }
        }
        previousRow = row;
        previousColumn = column;

        const std::string border(ROBOT_COLS * 2, '-');
        std::cout << "\033[H\033[1;96m콘솔 로봇\033[0m\033[K\n"
                  << '+' << border << "+\033[K\n";
        for (int r = 0; r < ROBOT_ROWS; r += 1) {
            std::cout << '|';
            for (int c = 0; c < ROBOT_COLS; c += 1) {
                if (r == row && c == column) {
                    std::cout << "\033[1;30;102m" << robotMark;
                } else {
                    const char* shade = (r + c) % 2 == 0 ? "\033[90;40m" : "\033[90;100m";
                    std::cout << shade << ". ";
                }
            }
            std::cout << "\033[0m|\033[K\n";
        }
        std::cout << '+' << border << "+\033[K\n"
                  << "동작: " << (moved ? "한 칸 이동" : "대기")
                  << "   위치: " << row << "행 " << column << "열\033[K\n"
                  << controls << "\033[K\n" << std::flush;
    }

};

#endif
