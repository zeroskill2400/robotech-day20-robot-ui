# Day20 콘솔 로봇

Ubuntu에서 각 교시의 파일을 받아 실행한다. 움직이는 것을 확인한 뒤 열어 둔 C++ 파일에서 방향을 하나씩 추가한다.

## 6교시 · 터미널에서 조종하기

Ubuntu 터미널을 열고 아래 명령을 한 줄씩 입력한다.

```sh
git clone https://github.com/zeroskill2400/robotech-day20-robot-ui.git robot-ui-6
cd robot-ui-6/06-console
g++ robot_control.cpp -o robot_control && ./robot_control
```

격자가 뜨면 영문 입력으로 `D`를 누른다. Enter 없이 3행 8열에서 3행 9열로 움직인다. 시작 상태에서 이동이 연결된 키는 `D`다. `Q`로 종료한다.

VS Code에서 `robot-ui-6` 폴더의 `06-console/robot_control.cpp`를 연다. `A` 분기를 먼저 채우고 저장한다. 같은 터미널에서 위의 마지막 줄을 다시 실행한다. `D`와 `A`를 한 번씩 눌러 처음 위치로 돌아오는지 확인한다. 그다음 `W`, `S`를 연결한다.

## 7교시 · 브라우저에서 조종하기

새 Ubuntu 터미널을 연다. `robot-ui-7` 폴더에 받아 7교시를 시작한다.

```sh
git clone https://github.com/zeroskill2400/robotech-day20-robot-ui.git robot-ui-7
cd robot-ui-7/07-ui
g++ robot_ui.cpp -o robot_ui && ./robot_ui
```

터미널을 켜 둔 채 같은 Ubuntu의 브라우저 주소창에 `http://127.0.0.1:8765`를 입력한다. `→` 클릭 한 번에 3행 8열에서 3행 9열로 간다. 처음에는 방향 버튼 중 `→`가 연결돼 있다.

VS Code에서 `robot-ui-7` 폴더의 `07-ui/robot_ui.cpp`를 연다. 먼저 `←` 버튼에 해당하는 `a` 분기를 채운다. 터미널에서 Ctrl+C를 누르고, 파일을 저장한 뒤 위의 마지막 줄을 다시 실행한다. 브라우저를 새로고침하고 `→`, `←`가 한 칸씩 움직이는지 확인한다.

화면에 보이는 위치와 터미널의 `C++ 위치`를 비교해 어느 줄에서 좌표가 달라지는지 찾는다. 그 뒤 위아래 버튼을 연결한다.
