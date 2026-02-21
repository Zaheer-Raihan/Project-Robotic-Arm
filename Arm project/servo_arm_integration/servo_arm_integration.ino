// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <ESP32Servo.h>

Servo myServo;

int servoPin = 13;
int currentAngle = 1;   // keep track of current position
int del = 12;

#define LED 2
#define active 23


// Define a data structure
typedef struct struct_message {
  char a;
} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const esp_now_recv_info_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  
  Serial.print("Character Value: ");
  Serial.println(myData.a);
  Serial.println();

  /////// function calling ////////
  controll(myData.a);
}

void setup() {
  // Set up Serial Monitor
  Serial.begin(115200);
  
  // pinMode(LED, OUTPUT);
  // digitalWrite(LED, HIGH);
  // pinMode(active, OUTPUT);
  // digitalWrite(active, HIGH);

  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  myServo.attach(servoPin, 500, 2400);
  myServo.write(currentAngle);  // start at 0
  //Serial.println("Type angle (0-180):");
  currentAngle = 0;
  myServo.write(currentAngle);
  
  // Register callback function
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {
  /////////////////////
}

void controll(char a){
  if(a == 's'){
    //digitalWrite(LED, HIGH);
    // if((digitalRead(active)) == LOW){
    //   digitalWrite(active, HIGH);
    //   digitalWrite(LED, HIGH);
    // }
    // else{
    //   digitalWrite(active, LOW);
    //   digitalWrite(LED, LOW);
    // }
  }

  
  else if(a == 'b'){
    if (currentAngle == 0) {
      for (currentAngle = 0; currentAngle <= 90; currentAngle++) {
        myServo.write(currentAngle);
        delay(del);  // adjust for speed (bigger = slower)
      }
    }
    else {
      for (currentAngle = 90; currentAngle > 0; currentAngle--) {
        myServo.write(currentAngle);
        delay(del + 10);
      }
      currentAngle = 0;
      delay(del + 10);
      myServo.write(currentAngle);
    }
  }


  else if(a == 'f'){
    if (currentAngle == 0) {
      for (currentAngle = 0; currentAngle < 90; currentAngle++) {
        myServo.write(currentAngle);
        delay(del);  // adjust for speed (bigger = slower)
      }
    }
    else {
      for (currentAngle = 90; currentAngle > 0; currentAngle--) {
        myServo.write(currentAngle);
        delay(del + 10);
      }
      currentAngle = 0;
      delay(del + 10);
      myServo.write(currentAngle);
    }
  }


  // else if(a == 'x'){

  // }

  delay(100);
}