# Day20 7교시 · 브라우저에서 조종하기

새 Ubuntu 터미널을 연다. `robot-ui-7` 폴더에 받아 7교시를 시작한다.

```sh
git clone https://github.com/zeroskill2400/robotech-day20-robot-ui.git robot-ui-7
cd robot-ui-7/07-ui
g++ robot_ui.cpp -o robot_ui && ./robot_ui
```

터미널을 켜 둔 채 같은 Ubuntu의 브라우저 주소창에 `http://127.0.0.1:8765`를 입력한다. `→` 클릭 한 번에 3행 8열에서 3행 9열로 간다. 처음에는 방향 버튼 중 `→`가 연결돼 있다.

VS Code에서 `robot-ui-7` 폴더의 `07-ui/robot_ui.cpp`를 연다. 먼저 `←` 버튼에 해당하는 `a` 분기를 채운다. 터미널에서 Ctrl+C를 누르고, 파일을 저장한 뒤 위의 마지막 줄을 다시 실행한다. 브라우저를 새로고침하고 `→`, `←`가 한 칸씩 움직이는지 확인한다.

화면에 보이는 위치와 터미널의 `C++ 위치`를 비교해 어느 줄에서 좌표가 달라지는지 찾는다. 그 뒤 위아래 버튼을 연결한다.
