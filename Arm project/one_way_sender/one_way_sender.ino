// Include Libraries
#include <esp_now.h>
#include <WiFi.h>

#define button_state 27

// MAC Address of responder - edit as required
uint8_t broadcastAddress[] = {0x40, 0x22, 0xD8, 0x4C, 0xA4, 0x6C};

// Define a data structure
typedef struct struct_message {
  char a;
} struct_message;

// Create a structured object
struct_message myData;

// Peer info
esp_now_peer_info_t peerInfo;

// Callback function called when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {
  
  // Set up Serial Monitor
  Serial.begin(115200);
 
  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register the send callback
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }

  pinMode(button_state, INPUT_PULLUP);
}

void loop() {

  // Create test data
  if((digitalRead(button_state)) == LOW){
    myData.a = 'f';
  }
  else{
    myData.a = 'x';
  }
  
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  Serial.println(result == ESP_OK ? "Sending confirmed" : "Sending error");
  //delay(2000);
}