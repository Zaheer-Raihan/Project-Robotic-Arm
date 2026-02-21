// Include Libraries
#include <esp_now.h>
#include <WiFi.h>


#define LED 2


// Define a data structure
typedef struct struct_message {
  char a;
} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const esp_now_recv_info_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Data received: ");
  Serial.println(len);
  Serial.print("Character Value: ");
  Serial.println(myData.a);
  Serial.println();

  if(myData.a == 's' | myData.a == 'f' | myData.a == 'b'){
    digitalWrite(LED, HIGH);
  }
  else if(myData.a == 'x'){
    digitalWrite(LED, LOW);
  }
}

void setup() {
  // Set up Serial Monitor
  Serial.begin(115200);
  
  pinMode(LED, OUTPUT);

  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Register callback function
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {

}