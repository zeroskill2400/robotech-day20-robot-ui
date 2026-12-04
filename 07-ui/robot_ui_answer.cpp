#include "../robot.hpp"
#include "robot_web.hpp"
using namespace std;

int main() {
    Robot robot;
    RobotWeb ui;
    if (!ui.ready()) {
        cerr << "8765번 포트를 열 수 없습니다. 이전 조종기를 종료하세요." << endl;
        return 1;
    }
    cout << "브라우저에서 http://127.0.0.1:8765 를 여세요." << endl;

    string command;
    while (ui.readCommand(command)) {
        if (command == "w") {
            // >>> 여기부터 작성
            robot.moveOneStep(-1, 0);
            // <<< 여기까지 작성
        } else if (command == "a") {
            robot.moveOneStep(0, -1);
        } else if (command == "s") {
            robot.moveOneStep(1, 0);
        } else if (command == "d") {
            // >>> 여기부터 작성
            robot.moveOneStep(0, 1);
            // <<< 여기까지 작성
        } else if (command == "reset") {
            robot = Robot{};
        }

        // >>> 여기부터 작성
        ui.showPosition(robot.getRow(), robot.getColumn());
        // <<< 여기까지 작성
    }
    return 0;
}
