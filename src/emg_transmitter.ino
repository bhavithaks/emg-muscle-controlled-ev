#include <RCSwitch.h>

RCSwitch mySwitch = RCSwitch();

int sensorPin = A0;     // emg sensor analog pin
int transmitPin = 10;   // 433 mhz rf transmitter data pin

void setup() {
  Serial.begin(9600);
  mySwitch.enableTransmit(transmitPin);
  Serial.println("rf transmitter ready...");
}

void loop() {
  // average 20 samples to smooth out raw emg noise
  long sum = 0;
  const int samples = 20;

  for (int i = 0; i < samples; i++) {
    sum += analogRead(sensorPin);
    delay(5);
  }

  int emgValue = sum / samples;
  int command = 0;

  if (emgValue > 900) {
    emgValue = 0;
  }

  // map averaged emg level to movement command
  if (emgValue == 0) {
    command = 0; // stop
    delay(2000);
  } else if (emgValue > 450) {
    command = 1; // forward
    delay(2000);
  } else if (emgValue > 400) {
    command = 2; // backward
    delay(2000);
  } else if (emgValue > 300) {
    command = 3; // left
    delay(2000);
  } else {
    command = 4; // right
    delay(2000);
  }

  Serial.print("emg: ");
  Serial.print(emgValue);
  Serial.print(" => command: ");
  Serial.println(command);

  mySwitch.send(command, 24);
  delay(100);
}
```[cite: 81, 82]

---

### Step 4: Add `src/emg_receiver.ino`
1. Go back to the **main repo page**.
2. Click **Add file → Create new file**.
3. In the filename box, type **`src/emg_receiver.ino`**.
4. Paste this code and click **Commit changes...**:

```cpp
#include <RCSwitch.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

RCSwitch mySwitch = RCSwitch();

// l298n motor driver pins
#define IN1 D1
#define IN2 D2
#define IN3 D3
#define IN4 D4

// wifi credentials (replace with your network before uploading)
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// http logging endpoint
String serverURL = "http://aislyntech.com/Api/w-update?";

void setup() {
  Serial.begin(9600);
  mySwitch.enableReceive(digitalPinToInterrupt(D5)); // rf receiver on D5 (GPIO14)
  Serial.println("rf receiver ready...");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopMotors();

  Serial.print("connecting to wifi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nwifi connected!");
  Serial.print("ip address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (mySwitch.available()) {
    int command = mySwitch.getReceivedValue();
    Serial.print("received command: ");
    Serial.println(command);

    if (command == 0) stopMotors();
    else if (command == 1) forward();
    else if (command == 2) backward();
    else if (command == 3) right();
    else if (command == 4) left();
    else Serial.println("unknown command!");

    sendToServer(command);
    mySwitch.resetAvailable();
  }
}

void forward() {
  Serial.println("moving forward");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void backward() {
  Serial.println("moving backward");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  Serial.println("turning right");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  Serial.println("turning left");
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  Serial.println("stopped");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void sendToServer(int command) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String url = serverURL + "EEG=" + String(command * 123) +
                 "&command=" + String(command) + "&id=1";

    Serial.print("sending to server: ");
    Serial.println(url);

    http.begin(client, url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.printf("http response code: %d\n", httpCode);
      if (httpCode == 200) {
        Serial.println("server ok (200)");
      } else {
        Serial.println("unexpected response code!");
      }
      String payload = http.getString();
      Serial.println("server response: " + payload);
    } else {
      Serial.printf("http error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end();
  } else {
    Serial.println("wifi disconnected!");
  }
}
```[cite: 82, 83, 84, 85, 86]

---

### Step 5: Upload the Two Pictures into `docs/`
Take clean screenshots/crops of these two pages from **`FINALLLLLLL_merged (1).pdf`** and save them with these exact lowercase filenames:
* **`prototype.png`** — Figure 4.12 (your assembled hardware prototype) on **page 55**[cite: 64]
* **`block_diagram.png`** — Figure 3.1 (Transmitter & Receiver block diagram) on **page 11**[cite: 20]

Then upload them so `docs/` sits at the top level (next to `src/` and `README.md`):
1. Go back to the **main repo page** (make sure you are **not** inside `src/`).
2. Click **Add file → Create new file**, type **`docs/temp.txt`**, and click **Commit changes...**.
3. Open the new **`docs`** folder → click **Add file → Upload files**.
4. Drag in **`prototype.png`** and **`block_diagram.png`** → click **Commit changes**.
5. Open **`temp.txt`** → click the **`...`** menu → **Delete file** → commit.

Refresh your main repo page and both images should render automatically inside `README.md`.
