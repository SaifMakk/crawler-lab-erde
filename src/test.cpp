#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <OPT3101.h>
#include <PubSubClient.h>
#include <markerpos.h>

#define STBY 22
#define IN1A 17
#define IN2A 19
#define IN1B 18
#define IN2B 5
#define Mode 23
#define SCL  26
#define SDA  27 

uint16_t amplitudes[3];
int16_t distances[3];
OPT3101 sensor;
bool c; 

void Forward(int Speed){
  analogWrite(IN1A,Speed);
  analogWrite(IN2A,0);
  analogWrite(IN1B,Speed);
  analogWrite(IN2B,0);
}

void ShortBrake(int Speed){
  analogWrite(IN1A,Speed);
  analogWrite(IN2A,255);
  analogWrite(IN1B,Speed);
  analogWrite(IN2B,255);
}

void Reverse(int Speed){
  analogWrite(IN1A,0);
  analogWrite(IN2A,Speed);
  analogWrite(IN1B,0);
  analogWrite(IN2B,Speed);
}

void TurnLeft(int Speed) {
  analogWrite(IN1A, 0);
  analogWrite(IN2A, Speed);
  analogWrite(IN1B, Speed);
  analogWrite(IN2B, 0);
}

void TurnRight(int Speed) {
  analogWrite(IN1A, Speed);
  analogWrite(IN2A, 0);
  analogWrite(IN1B, 0);
  analogWrite(IN2B, Speed);
}

void readSensor(int16_t* distances) {
  if (sensor.isSampleDone()) {
    sensor.readOutputRegs();
    distances[sensor.channelUsed] = sensor.distanceMillimeters;
   // amplitudes[sensor.channelUsed] = sensor.amplitude;
    // Switch to the next channel and start a new sample
    sensor.nextChannel();
    sensor.startSample();
  }
}

void setup() {
  pinMode(STBY,OUTPUT);
  pinMode(IN1A,OUTPUT);
  pinMode(IN2A,OUTPUT);
  pinMode(IN1B,OUTPUT);
  pinMode(IN2B,OUTPUT);
  pinMode(Mode,OUTPUT);
  digitalWrite(Mode,LOW);
  digitalWrite(STBY,HIGH);
  Serial.begin(9600);
  Wire.begin (SDA, SCL);

  sensor.init();
  if (sensor.getLastError())
  {
    Serial.print(F("Failed to initialize OPT3101: error "));
    Serial.println(sensor.getLastError());
    while (1) {}
  }

  sensor.setFrameTiming(256);
  sensor.setChannel(0);
  sensor.setBrightness(OPT3101Brightness::Adaptive);

  sensor.startSample();
}

void loop() {
  // Read sensor data
  readSensor(distances );

  // Check if obstacle is detected within a certain distance
  if (  distances[1] < 60 || distances[0] < 40 || distances[2] < 40  ) {
    // Reverse and turn
    Reverse(255);
    while ((distances[1] < 80))
    {
     readSensor(distances );
    }
    
    if (distances[0] > distances[2]) {
      TurnLeft(255);
      int16_t speicher =distances[0];
      while ((distances[1] < speicher))
    {
     readSensor(distances );
    }
    } else {
      TurnRight(255);
      int16_t speicher =distances[2];
       while ((distances[1] < speicher))
    {
     readSensor(distances );
    }
    }
    
  } else {
    // Forward
    Forward(255);
  }
  
}








