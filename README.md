# Day20 콘솔 로봇

Ubuntu에서 기존 수업에 쓰던 Git, g++와 웹 브라우저를 사용한다.

## 수업 저장소 받기

Ubuntu 터미널에서 실행한다.

```sh
git clone https://github.com/zeroskill2400/robotech-day20-robot-ui.git robot-ui
cd robot-ui
```

## 6교시 · 터미널 조종

```sh
cd 06-console
g++ robot_step.cpp -o robot_step
./robot_step
```

영문 입력 상태에서 D를 한 번 누르면 한 칸 움직인다. Q로 종료한다.

`robot_both.cpp`의 표시를 채워 왼쪽 이동을 붙인다. 이어 `robot_control.cpp`에서 표시를 채워 WASD 네 방향을 완성한다.

```sh
g++ robot_control.cpp -o robot_control
./robot_control
```

완성 예제를 실행하려면 컴파일할 파일을 `robot_control_answer.cpp`로 바꾼다.

## 7교시 · 브라우저 조종

6교시 폴더에서 Q로 프로그램을 종료한 뒤 터미널에 입력한다.

```sh
cd ../07-ui
g++ robot_ui_answer.cpp -o robot_ui
./robot_ui
```

브라우저에서 `http://127.0.0.1:8765`를 연다. 처음 화면은 3행 8열이고 오른쪽 버튼을 한 번 클릭하면 3행 9열이다.

Ctrl+C로 종료한 뒤 `robot_ui.cpp`의 작성 표시 세 곳을 채운다. 아래 명령으로 다시 실행해 화면을 확인한다.

```sh
g++ robot_ui.cpp -o robot_ui
./robot_ui
```
