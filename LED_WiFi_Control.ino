#include <WiFi.h>
#include <WebServer.h>

// WiFi name & password (ESP32 will create this WiFi)
const char *ssid = "ESP32-Test";
const char *password = "12345678";

// Create web server at port 80
WebServer server(80);

// Built-in LED pin (ESP32 onboard LED)
int ledPin = 2;


// HTML webpage (what your phone will see)
String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>ESP32 LED Control</title>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{
  text-align:center;
  font-family:Arial;
  background-color:#f2f2f2;
}
button{
  padding:15px 30px;
  font-size:20px;
  margin:10px;
  border:none;
  border-radius:10px;
}
.on{background-color:green;color:white;}
.off{background-color:red;color:white;}
</style>
</head>

<body>
<h2>ESP32 LED Controller</h2>
<a href="/on"><button class="on">ON</button></a>
<a href="/off"><button class="off">OFF</button></a>
</body>
</html>
)rawliteral";


// When user opens 192.168.4.1
void handleRoot() {
  server.send(200, "text/html", webpage);
}

// LED ON
void handleOn() {
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/html", webpage);
}

// LED OFF
void handleOff() {
  digitalWrite(ledPin, LOW);
  server.send(200, "text/html", webpage);
}



void setup() {

  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);

  // Start ESP32 as WiFi hotspot
  WiFi.softAP(ssid, password);

  Serial.println("WiFi Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Webpage paths
  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}
