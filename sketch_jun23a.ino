#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define SERVICE_UUID           "4FAFC201-1FB5-459E-8FCC-C5C9C331914B"
#define CHARACTERISTIC_UUID    "BEB5483E-36E1-4688-B7F5-EA07361B26A8"

const int motorPin = 12;      
const int pwmFreq = 200;       
const int pwmResolution = 8;   

int currentCommand = 0;


class MyCallbacks: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      String rxValue = pCharacteristic->getValue();
      if (rxValue.length() > 0) {
        char cmd = rxValue[0];
        if (cmd == '1') {
          currentCommand = 1;
          Serial.println("Received: 1 -> Playing Heartbeat (PWM)");
        }
        else if (cmd == '2') {
          currentCommand = 2;
          Serial.println("Received: 2 -> Playing Alert (PWM)");
        }
        else if (cmd == '3') {
          currentCommand = 3;
          Serial.println("Received: 3 -> Playing Smooth Wave (PWM)");
        }
      }
    }
};

void setup() {
  Serial.begin(115200);
  
 
  ledcAttach(motorPin, pwmFreq, pwmResolution);
  ledcWrite(motorPin, 0); // 


  BLEDevice::init("SSS_Tactile_Module");
  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_READ |
                                         BLECharacteristic::PROPERTY_WRITE
                                       );

  pCharacteristic->setCallbacks(new MyCallbacks());
  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  BLEDevice::startAdvertising();
  
  Serial.println("Bluetooth Ready! Waiting for commands...");
}

void loop() {
  if (currentCommand == 1) {
    playHeartbeat();
    currentCommand = 0; 
  } 
  else if (currentCommand == 2) {
    playAlertBursts();
    currentCommand = 0;
  } 
  else if (currentCommand == 3) {
    playSmoothWave();
    currentCommand = 0;
  }
  delay(50);
}



void playHeartbeat() {
  
  ledcWrite(motorPin, 150); 
  delay(150);
  ledcWrite(motorPin, 0);   
  delay(150);
 
  ledcWrite(motorPin, 255); 
  delay(200);
  ledcWrite(motorPin, 0);   
}

void playAlertBursts() {
 
  for (int i = 0; i < 3; i++) {
    ledcWrite(motorPin, 255); 
    delay(100);
    ledcWrite(motorPin, 0);   
    delay(100);
  }
}

void playSmoothWave() {
  
  for (int duty = 0; duty <= 255; duty += 5) {
    ledcWrite(motorPin, duty);
    delay(20);
  }

  for (int duty = 255; duty >= 0; duty -= 5) {
    ledcWrite(motorPin, duty);
    delay(20);
  }
  ledcWrite(motorPin, 0); 
}