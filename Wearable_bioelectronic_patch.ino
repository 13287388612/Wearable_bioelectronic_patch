#include <ArduinoBLE.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"               //！！！温度超过35℃，通道2打开，即LED亮，进行PDT；30s后关闭通道2，通道3打开，进行电刺激治疗

Adafruit_SHT31 sht31 = Adafruit_SHT31();


short previousTemperature = 0;
float temperature = 0;

const int ledPin = LED_BUILTIN; // pin to use for the LED
int redled=2;
int greenled=3;
int i=0;

BLEService healthService("1809"); // Standard Environmental Sensing service
//BLEService ledService("180A"); // BLE LED Service

BLEIntCharacteristic tempCharacteristic("2A6E", BLERead | BLENotify); 
BLEByteCharacteristic switchCharacteristic("2A57", BLERead |  BLENotify);   //设备信息2A57,可被主机读取或写入 ;语法：(uuid,index)


void Timer(int j) 
{
 for(j=0;j<30 ;j++)      //延迟30s
 {
  delay(1000);          //1000ms=1s
 }
}

void setup() {
  // put your setup code here, to run once:

/* 串口初始化 */
  Serial.begin(9600);
  
 /* 温湿度初始化 */
  if (! sht31.begin(0x44))
 {  
    Serial.println("Couldn't find SHT31");
    while (1) delay(1);
  }

/* 蓝牙初始化 */

  if (!BLE.begin()) 
  {
    Serial.println("starting BLE failed!");
    while (1);
  }

  BLE.setLocalName("Double");
  BLE.setAdvertisedService(healthService); // Advertise environment service
  BLE.setAdvertisedService(ledService);
   
  // add the characteristic to the service
  healthService.addCharacteristic(tempCharacteristic);     // Add temperature characteristic
  ledService.addCharacteristic(switchCharacteristic);
  
  BLE.addService(healthService); // Add health temperature  service
  BLE.addService(ledService); // Add led service
  
  // set the initial value for the characeristic:
  tempCharacteristic.setValue(0);     // Set initial temperature value
 
 // start advertising
  BLE.advertise();

  Serial.print("Peripheral device MAC: ");
  Serial.println(BLE.address());
  Serial.println("Waiting for connections...");
  
  Serial.println(F("system initialization complete! "));
}

void loop() {
  // listen for BLE peripherals to connect:
  BLEDevice central = BLE.central();

  if(central)
  { 
    Serial.print("Connected to central MAC: ");
    Serial.println(central.address()); // Central's BT address:
    digitalWrite(LED_BUILTIN, LOW); // Turn on the LED to indicate the connection
    while (central.connected()) 
    {
      temperature = sht31.readTemperature();  
      if (! isnan(temperature))   // check if 'is not a number'
        {  
          Serial.print(temperature,2);
          Serial.println(F(" °C"));
          tempCharacteristic.writeValue((float)(temperature*100 )); // Update characteristic
          delay(2000);
          if(temperature*100>=35)
              {
                digitalWrite(2, HIGH);            // will turn the LED on
                digitalWrite(3, LOW);         // will turn the LED off
                delay(5400000);
                //Timer(i);  
                digitalWrite(2,LOW);     
                digitalWrite(3, HIGH);         //   3通道打开，电刺激开始，并持续xxs
                delay(3600000);
                //Timer(i);  
                digitalWrite(3,LOW); 
             }
          else{
                digitalWrite(2,LOW);     
                digitalWrite(3, HIGH);         //   3通道打开，电刺激开始，并持续xxs
                delay(3600000);
                //Timer(i);  
                digitalWrite(3,LOW); 
              }
        }
   }
    digitalWrite(LED_BUILTIN, HIGH); 
 }
}