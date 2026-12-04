#ifndef ROBOT_WEB_HPP
#define ROBOT_WEB_HPP

#include <arpa/inet.h>
#include <cctype>
#include <csignal>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

class RobotWeb {
    static constexpr int port = 8765;
    int listener = -1;
    int client = -1;

    struct Request {
        std::string method;
        std::string path;
        std::string origin;
        std::string body;
    };

    static const char* page() {
        return R"ROBOT_UI(
<!doctype html>
<html lang="ko">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>콘솔 로봇 조종기</title>
<style>
  :root {
    color-scheme: dark;
    font-family: "Apple SD Gothic Neo", "Malgun Gothic", system-ui, sans-serif;
    background: #111820;
    color: #f1f5f6;
  }
  * { box-sizing: border-box; }
  body {
    margin: 0;
    min-height: 100vh;
    padding: clamp(20px, 6vw, 64px) clamp(16px, 5vw, 36px);
    background: radial-gradient(ellipse at top, #21363a, transparent 64%);
  }
  main { max-width: 760px; margin: 0 auto; }
  header { display: flex; align-items: end; justify-content: space-between; gap: 12px; margin-bottom: 18px; }
  h1 { margin: 0; font-size: clamp(24px, 5vw, 34px); letter-spacing: -.045em; }
  #position { margin: 0; padding: 7px 10px; color: #9ef5be; background: #182a28; border: 1px solid #395249; border-radius: 7px; white-space: nowrap; font: 600 13px ui-monospace, monospace; }
  #board {
    position: relative;
    aspect-ratio: 17 / 7;
    overflow: hidden;
    border: 1px solid #4a605e;
    border-radius: 10px;
    background-color: #182824;
    background-image:
      linear-gradient(to right, #354843 1px, transparent 1px),
      linear-gradient(to bottom, #354843 1px, transparent 1px),
      radial-gradient(circle, #4b6159 1px, transparent 1.8px);
    background-size: calc(100% / 17) calc(100% / 7);
  }
  #robot {
    position: absolute;
    left: 0;
    top: 0;
    width: calc(100% / 17);
    height: calc(100% / 7);
    display: grid;
    place-items: center;
    translate: calc(var(--col, 8) * 100%) calc(var(--row, 3) * 100%);
    transition: translate 100ms ease-out;
  }
  .body {
    position: relative;
    width: 75%;
    height: 66%;
    border-radius: 5px;
    background: #94f7b4;
    box-shadow: 0 0 14px #87fbad50;
    color: #10271a;
    font-size: clamp(8px, 2vw, 16px);
    font-weight: 850;
    display: grid;
    place-items: center;
    rotate: var(--angle, 0deg);
  }
  .body::after {
    position: absolute;
    right: -12%;
    width: 22%;
    height: 48%;
    background: inherit;
    clip-path: polygon(0 0, 100% 50%, 0 100%);
    content: "";
  }
  .body span { rotate: calc(-1 * var(--angle, 0deg)); }
  .controls { display: flex; justify-content: space-between; align-items: center; gap: 24px; margin-top: 20px; }
  .pad { display: grid; grid-template-columns: repeat(3, 52px); gap: 6px; }
  .pad button { width: 52px; height: 50px; }
  .pad .up { grid-column: 2; }
  .pad .left { grid-row: 2; grid-column: 1; }
  .pad .down { grid-row: 2; grid-column: 2; }
  .pad .right { grid-row: 2; grid-column: 3; }
  button {
    border: 1px solid #4b5c64;
    border-radius: 8px;
    background: #23323a;
    color: #f1f5f6;
    cursor: pointer;
    font: inherit;
    touch-action: manipulation;
  }
  .pad button { font-size: 24px; line-height: 1; }
  button:hover { background: #35494d; }
  button:active { background: #94f7b4; color: #152b20; }
  button:focus-visible { outline: 2px solid #94f7b4; outline-offset: 3px; }
  button:disabled { opacity: .45; cursor: default; }
  #reset { padding: 9px 12px; font-size: 14px; }
  .help { margin: 10px 0 0; font-size: 13px; color: #b5c6cb; }
  @media (max-width: 460px) {
    .controls { gap: 16px; align-items: start; }
    .pad { grid-template-columns: repeat(3, 44px); }
    .pad button { width: 44px; height: 44px; }
    .help { max-width: 140px; }
  }
  @media (prefers-reduced-motion: reduce) { #robot { transition: none; } }
</style>
</head>
<body>
<main>
  <header>
    <h1>콘솔 로봇</h1>
    <p id="position" aria-live="polite">조종기 준비 중</p>
  </header>
  <div id="board" aria-label="7행 17열 로봇 격자">
    <div id="robot" aria-hidden="true"><div class="body"><span>R</span></div></div>
  </div>
  <div class="controls">
    <div class="pad" role="group" aria-label="한 칸 이동">
      <button class="up" data-direction="up" aria-label="위로 한 칸" disabled>↑</button>
      <button class="left" data-direction="left" aria-label="왼쪽으로 한 칸" disabled>←</button>
      <button class="down" data-direction="down" aria-label="아래로 한 칸" disabled>↓</button>
      <button class="right" data-direction="right" aria-label="오른쪽으로 한 칸" disabled>→</button>
    </div>
    <div>
      <button id="reset" type="button" disabled>처음 위치</button>
      <p class="help">클릭하거나 WASD·방향키를 눌러 한 칸씩 이동하세요.</p>
    </div>
  </div>
</main>
<script type="module">
const robot = document.querySelector("#robot");
const readout = document.querySelector("#position");
const help = document.querySelector(".help");
const arrows = [...document.querySelectorAll("[data-direction]")];
const reset = document.querySelector("#reset");
const directions = {
  up: ["w", -90], left: ["a", 180], down: ["s", 90], right: ["d", 0],
};
const keys = {
  w: "up", a: "left", s: "down", d: "right",
  arrowup: "up", arrowleft: "left", arrowdown: "down", arrowright: "right",
};

function draw(position, angle) {
  robot.style.setProperty("--row", position.row);
  robot.style.setProperty("--col", position.column);
  robot.style.setProperty("--angle", angle + "deg");
  readout.textContent = position.row + "행 " + position.column + "열";
}

async function readResponse(response) {
  const position = await response.json();
  if (!response.ok) throw Error(position.error || "C++ 좌표를 읽지 못했습니다.");
  return position;
}

function showError(error) {
  help.textContent = error.message;
}

if (location.protocol === "file:") {
  readout.textContent = "서버 실행 필요";
  help.textContent = "터미널에서 ./robot_ui를 실행하고 http://127.0.0.1:8765를 여세요.";
} else {
  try {
    const initial = await readResponse(await fetch("/state"));
    draw(initial, 0);
    let pending = Promise.resolve();
    function drive(command, angle) {
      pending = pending.then(async () => {
        const response = await fetch("/move", {method: "POST", body: command});
        draw(await readResponse(response), angle);
      }).catch(showError);
    }

    for (const arrow of arrows) {
      arrow.addEventListener("click", () => drive(...directions[arrow.dataset.direction]));
      arrow.disabled = false;
    }
    reset.addEventListener("click", () => drive("reset", 0));
    reset.disabled = false;
    document.addEventListener("keydown", event => {
      if (event.altKey || event.ctrlKey || event.metaKey) return;
      const direction = keys[event.key.toLowerCase()];
      if (!direction) return;
      event.preventDefault();
      if (!event.repeat) drive(...directions[direction]);
    });
  } catch (error) {
    readout.textContent = "C++ 연결 확인";
    showError(error);
  }
}
</script>
</body>
</html>

)ROBOT_UI";
    }

    static bool readRequest(int fd, Request& request) {
        std::string input;
        char chunk[1024];
        std::size_t headerEnd = std::string::npos;
        while (headerEnd == std::string::npos && input.size() <= 8192) {
            const auto size = recv(fd, chunk, sizeof chunk, 0);
            if (size <= 0) return false;
            input.append(chunk, static_cast<std::size_t>(size));
            headerEnd = input.find("\r\n\r\n");
        }
        if (headerEnd == std::string::npos || headerEnd > 8192) return false;

        std::istringstream header(input.substr(0, headerEnd));
        std::string line;
        if (!std::getline(header, line)) return false;
        std::istringstream start(line);
        if (!(start >> request.method >> request.path)) return false;

        int bodySize = 0;
        while (std::getline(header, line)) {
            const auto colon = line.find(':');
            if (colon == std::string::npos) continue;
            std::string key = line.substr(0, colon);
            for (char& ch : key) {
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            }
            std::istringstream value(line.substr(colon + 1));
            if (key == "content-length") {
                if (!(value >> bodySize) || bodySize < 0 || bodySize > 16) return false;
            } else if (key == "origin") {
                value >> request.origin;
            }
        }

        const std::size_t bodyStart = headerEnd + 4;
        const auto end = bodyStart + static_cast<std::size_t>(bodySize);
        while (input.size() < end) {
            const auto size = recv(fd, chunk, sizeof chunk, 0);
            if (size <= 0) return false;
            input.append(chunk, static_cast<std::size_t>(size));
        }
        request.body = input.substr(bodyStart, bodySize);
        return true;
    }

    void reply(const char* status, const char* type, const std::string& body) {
        const std::string output = std::string("HTTP/1.1 ") + status
            + "\r\nConnection: close\r\nCache-Control: no-store\r\nContent-Type: " + type
            + "\r\nContent-Length: " + std::to_string(body.size()) + "\r\n\r\n" + body;
        std::size_t sent = 0;
        while (sent < output.size()) {
            const auto size = send(client, output.data() + sent, output.size() - sent, 0);
            if (size <= 0) break;
            sent += static_cast<std::size_t>(size);
        }
        close(client);
        client = -1;
    }

public:
    RobotWeb() {
        std::signal(SIGPIPE, SIG_IGN);
        listener = socket(AF_INET, SOCK_STREAM, 0);
        if (listener < 0) return;

        const int reuse = 1;
        setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof reuse);
        sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        local.sin_port = htons(port);

        if (bind(listener, reinterpret_cast<sockaddr*>(&local), sizeof local) != 0 ||
            listen(listener, 8) != 0) {
            close(listener);
            listener = -1;
        }
    }

    RobotWeb(const RobotWeb&) = delete;
    RobotWeb& operator=(const RobotWeb&) = delete;

    ~RobotWeb() {
        if (client >= 0) close(client);
        if (listener >= 0) close(listener);
    }

    bool ready() const {
        return listener >= 0;
    }

    bool readCommand(std::string& command) {
        while (true) {
            client = accept(listener, nullptr, nullptr);
            if (client < 0) return false;
            const timeval timeout{1, 0};
            setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout);
            setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout);

            Request request;
            if (!readRequest(client, request)) {
                reply("400 Bad Request", "text/plain", "Invalid request");
            } else if (request.method == "GET" && request.path == "/") {
                reply("200 OK", "text/html; charset=utf-8", page());
            } else if (request.method == "GET" && request.path == "/state") {
                command = "state";
                return true;
            } else if (request.method == "POST" && request.path == "/move") {
                if (!request.origin.empty() && request.origin != "http://127.0.0.1:8765" &&
                    request.origin != "http://localhost:8765") {
                    reply("403 Forbidden", "text/plain", "Local origin required");
                    continue;
                }
                const auto& key = request.body;
                if (key == "w" || key == "a" || key == "s" || key == "d" || key == "reset") {
                    command = key;
                    return true;
                }
                reply("400 Bad Request", "application/json; charset=utf-8",
                      "{\"error\":\"이동 명령을 확인하세요.\"}");
            } else {
                reply("404 Not Found", "text/plain", "Not found");
            }
        }
    }

    void showPosition(int row, int column) {
        reply("200 OK", "application/json; charset=utf-8",
              "{\"row\":" + std::to_string(row) + ",\"column\":" + std::to_string(column) + "}");
    }
};

#endif
