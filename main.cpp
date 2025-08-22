#include <ESP8266WiFi.h>
#include <ESP8266Ping.h>

const char* ssid     = "FIBERNET";
const char* password = "pass1342";

// Relay pins (adjust if needed)
const int relayPins[4] = {5, 4, 0, 2};  
// NodeMCU pins: D1=5, D2=4, D3=0, D4=2

// Target to ping
IPAddress remote_ip(8, 8, 8, 8);

void relaySelfTest() {
  Serial.println("Starting relay self-test...");
  for (int i = 0; i < 4; i++) {
    Serial.printf("Testing relay %d...\n", i+1);
    digitalWrite(relayPins[i], LOW);   // Turn relay ON (LOW=ON for most modules)
    delay(1000);
    digitalWrite(relayPins[i], HIGH);  // Turn relay OFF
    delay(500);
  }
  Serial.println("Relay self-test done.");
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_BUILTIN, OUTPUT);  

  // Initialize all relay pins
  for (int i = 0; i < 4; i++) {
    pinMode(relayPins[i], OUTPUT);
    digitalWrite(relayPins[i], HIGH); // Keep OFF initially
  }

  // Run relay self-test
  relaySelfTest();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_BUILTIN, LOW);   // Blink while connecting
    delay(300);
    digitalWrite(LED_BUILTIN, HIGH);
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    // Wi-Fi down → slow blink
    Serial.println("WiFi disconnected...");
    WiFi.reconnect();
    digitalWrite(LED_BUILTIN, LOW);
    delay(500);
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);
    return;
  }

  // Wi-Fi connected → test internet
  bool success = Ping.ping(remote_ip, 3);

  if (success) {
    Serial.println("Internet OK");
    digitalWrite(LED_BUILTIN, LOW); // steady ON = all good
  } else {
    Serial.println("No internet! Restarting router...");
    // Fast blink = no internet
    for (int i = 0; i < 10; i++) {
      digitalWrite(LED_BUILTIN, LOW);
      delay(100);
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
    }
    // Power cycle router (relay 1 assumed as router control)
    digitalWrite(relayPins[0], LOW);  // OFF
    delay(5000);
    digitalWrite(relayPins[0], HIGH); // ON
    delay(180000);                // wait 3 minutes before retrying
  }

  delay(10000); // Check every 10s
}
