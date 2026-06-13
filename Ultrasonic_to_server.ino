Since your code uses pin definitions like D2 and D6, you are definitely using a NodeMCU or Wemos D1 Mini style **ESP8266** board.
If you want a **direct web dashboard without an internet connection**, the best approach is to configure your ESP8266 as a **Wi-Fi Access Point (AP)**. It will host its own local Wi-Fi network and a local web server.
### How to use it:
 1. Upload the code below to your ESP8266.
 2. Grab your phone or computer and connect to the Wi-Fi network named **"Ultrasonic_Dashboard"** (Password: **12345678**).
 3. Open a web browser and type http://192.168.4.1 into the address bar.
 4. You will see a clean, distraction-free dashboard that automatically refreshes the distance reading every 5 seconds.
### Modified ESP8266 Local Web Server Code
```cpp
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "Ultrasonic_Dashboard";
const char* password = "12345678";

ESP8266WebServer server(80);

const int trigPin = D2;
const int echoPin = D6;
long duration;
int distance;

void handleRoot() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\" http-equiv=\"refresh\" content=\"5\">";
  html += "<style>body{font-family:Arial; text-align:center; margin-top:50px; background:#f4f4f9;}";
  html += ".card{background:white; padding:30px; border-radius:10px; display:inline-block; box-shadow:0 4px 8px rgba(0,0,0,0.1);}";
  html += "h1{color:#333;} .value{font-size:48px; color:#007bff; font-weight:bold;}</style></head><body>";
  html += "<div class='card'><h1>Ultrasonic Distance Sensor</h1>";
  html += "<div class='value'>" + String(distance) + " <span style='font-size:24px;'>cm</span></div>";
  html += "<p>Updating every 5 seconds...</p></div></body></html>";
  
  server.send(200, "text/html", html);
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);

  WiFi.softAP(ssid, password);
  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(100); 
}

```
