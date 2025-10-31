#include <ESP8266WiFi.h>
#include <espnow.h>

#define analogPin A0 //RainDrop sensor Data Pin

// REPLACE WITH RECEIVER MAC Address
// 4C:75:25:37:1F:2C 

//4c:75:25:37:1f:2c -- 0x58, 0xbf, 0x25, 0xda, 0xc9, 0xc8
uint8_t broadcastAddress[] = {0x4c, 0x75, 0x25, 0x37, 0x1f, 0x2c};

// Structure example to send data
// Must match the receiver structure


typedef struct analog_messagedata {
  uint16_t RainDropSensor = 0;
  uint32_t time = 0;
  
} analog_messagedata;

// Create a struct_message called myData
analog_messagedata myanalogData;

unsigned long lastTime = 0;  
unsigned long timerDelay = 2000;  // send readings timer

// Callback when data is sent
void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  Serial.print(". Last Packet Send Status: ");
  if (sendStatus == 0){
    Serial.println(". Delivery success");
  }
  else{
    Serial.println("Delivery fail");
  }
}
 
void setup() {
  // Init Serial Monitor
  Serial.begin(115200);
  pinMode(analogPin, INPUT);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
}
 
void loop() {
    delay(20);

    // Organizando dados a enviar
    //uint8_t data[sizeof(myanalogData)];
   // memcpy(data, &myanalogData, sizeof(myanalogData));
    //uint8_t len = sizeof(data);
    
    myanalogData.RainDropSensor = analogRead(analogPin);
    Serial.print(". RainDropSensor: ");
    Serial.print(myanalogData.RainDropSensor);
    myanalogData.time = millis();
    Serial.print(". Time: ");
    Serial.print(myanalogData.time);
    Serial.print(". analogRead(analogPin): ");
    Serial.print(analogRead(analogPin));

    // Send message via ESP-NOW
    esp_now_send(broadcastAddress, (uint8_t *) &myanalogData, sizeof(myanalogData));

}