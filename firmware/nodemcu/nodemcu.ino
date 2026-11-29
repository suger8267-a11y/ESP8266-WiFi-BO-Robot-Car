
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "RobotCar";
const char* password = "robot123";

ESP8266WebServer server(80);

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Robot Car Remote</title>

<style>
* { box-sizing: border-box; }

body {
  margin: 0;
  background: #101827;
  color: white;
  font-family: Arial, sans-serif;
  text-align: center;
}

header {
  background: #1b2940;
  padding: 24px 10px;
}

h1 { margin: 0; font-size: 26px; }

.status {
  color: #35d49a;
  margin-top: 10px;
  font-size: 13px;
}

.panel {
  max-width: 360px;
  margin: 30px auto;
  padding: 15px;
}

h3 {
  color: #a9bad1;
  font-size: 15px;
  letter-spacing: 2px;
  margin-bottom: 25px;
}

.controls {
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: 13px;
}

button {
  height: 82px;
  border: none;
  border-radius: 18px;
  color: white;
  font-size: 38px;
  font-weight: bold;
  cursor: pointer;
  background: #263b59;
  box-shadow: 0 5px 0 #17263a;
  touch-action: manipulation;
}

button:active {
  transform: translateY(4px);
  box-shadow: none;
}

.empty { visibility: hidden; }

.forward, .backward {
  background: #1678df;
  box-shadow: 0 5px 0 #104b91;
}

.stop {
  background: #e84152;
  font-size: 17px;
  box-shadow: 0 5px 0 #9d2635;
}

.message {
  margin-top: 25px;
  color: #a9bad1;
  font-size: 14px;
}
</style>
</head>

<body>

<header>
  <h1>ROBOT CAR</h1>
  <div class="status">WIFI CONNECTED</div>
</header>

<div class="panel">

<h3>DIRECTION CONTROL</h3>

<div class="controls">
  <div class="empty"></div>
  <button class="forward" onclick="send('F')">&#8593;</button>
  <div class="empty"></div>

  <button onclick="send('L')">&#8592;</button>
  <button class="stop" onclick="send('S')">STOP</button>
  <button onclick="send('R')">&#8594;</button>

  <div class="empty"></div>
  <button class="backward" onclick="send('B')">&#8595;</button>
  <div class="empty"></div>
</div>

<div class="message" id="message">
  READY TO CONTROL
</div>

</div>

<script>
function send(command) {
  fetch("/" + command)
    .then(response => {
      if (!response.ok) throw new Error();

      document.getElementById("message").innerText =
        "COMMAND SENT";
    })
    .catch(() => {
      document.getElementById("message").innerText =
        "CONNECTION ERROR";
    });
}
</script>

</body>
</html>
)rawliteral";

void sendCommand(char command) {
  Serial.write(command);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(9600);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  server.on("/", []() {
    server.send_P(200, "text/html", PAGE);
  });

  server.on("/F", [](){ sendCommand('F'); });
  server.on("/B", [](){ sendCommand('B'); });
  server.on("/L", [](){ sendCommand('L'); });
  server.on("/R", [](){ sendCommand('R'); });
  server.on("/S", [](){ sendCommand('S'); });

  server.begin();
}

void loop() {
  server.handleClient();
}
