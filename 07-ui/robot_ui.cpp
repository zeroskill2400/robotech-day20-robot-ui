#include <iostream>
#include <string>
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
        if (command == "d") {
            robot.moveOneStep(0, 1);
        } else if (command == "a") {
            // >>> 여기부터 작성
            // 왼쪽 버튼을 눌렀을 때 왼쪽으로 한 칸
            // <<< 여기까지 작성
        } else if (command == "w") {
            // >>> 여기부터 작성
            // 위쪽 버튼을 눌렀을 때 위로 한 칸
            // <<< 여기까지 작성
        } else if (command == "s") {
            // >>> 여기부터 작성
            // 아래쪽 버튼을 눌렀을 때 아래로 한 칸
            // <<< 여기까지 작성
        } else if (command == "reset") {
            robot = Robot{};
        }

        if (command != "state") {
            cout << command << " 입력 | C++ 위치 "
                 << robot.getRow() << "행 " << robot.getColumn() << "열" << endl;
        }
        // >>> 여기부터 작성
        ui.showPosition(robot.getRow(), robot.getColumn());
        // <<< 여기까지 작성
    }
    return 0;
}
