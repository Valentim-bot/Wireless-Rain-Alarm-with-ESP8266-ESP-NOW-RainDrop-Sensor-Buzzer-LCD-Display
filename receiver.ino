#include <ESP8266WiFi.h>
#include <espnow.h>
#include <Wire.h>
#include <LCD-I2C.h>

// Initialize the LCD: I2C address 0x27, 16 columns, 2 rows
LCD_I2C lcd(0x27, 16, 2); // Address 0x27, Columns 16, rows 2

/*
ESP8266........................LCD I2C DISPLAY

D0, GPIO5 ...................... SCL 
D1, GPIO4 ...................... SDA  
Vin ............................ Vcc 
GND ............................ GND
*/

const int buzzer = D3;
const int ledPin = D4;

// Structure to receive analog raindrop sensor data
typedef struct analog_messagedata {
  uint16_t RainDropSensor;
  uint16_t time = 0;
} analog_messagedata;

analog_messagedata myRainDropData;

String lastMessage = ""; // Prevent repeated LCD updates

volatile bool newData = false;
volatile double receiveRainDropData = 0.0;

void displayMessage(const String& message) {
  if (message != lastMessage) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(message);
    lastMessage = message;
  }
}

// Callback when data is received
void OnDataRecv(uint8_t * mac, uint8_t *incomingData, uint8_t len) {
  memcpy(&myRainDropData, incomingData, sizeof(myRainDropData));
  receiveRainDropData = myRainDropData.RainDropSensor;
  newData = true;
}

void setup() {
  pinMode(buzzer, OUTPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  Wire.begin();
  lcd.begin(&Wire);
  lcd.display();
  lcd.backlight();
  displayMessage("Waiting Data...");

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
  if (newData) {
    newData = false;
    double rain = receiveRainDropData;

    Serial.print("Sensor Value: ");
    Serial.println(rain);

    if (rain > 1000) {
      displayMessage("No Rain Detected");
      noTone(buzzer);
    } else {
      displayMessage("Rain Detected!");
      tone(buzzer, 2000); // Constant frequency
    }
  }
}
