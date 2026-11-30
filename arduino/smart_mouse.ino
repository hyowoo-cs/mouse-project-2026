/*
 * Smart Mouse - Arduino Firmware
 * Temperature control with Peltier element and heart rate monitoring
 *
 * Hardware:
 * - Temperature sensor (e.g., DS18B20 or LM35)
 * - Heart rate sensor (e.g., MAX30100 or simple pulse sensor)
 * - Peltier element with H-bridge or relay control
 * - Cooling fan
 */

#include <OneWire.h>
#include <DallasTemperature.h>

// Pin definitions
#define TEMP_SENSOR_PIN 2
#define HEART_RATE_PIN A0
#define PELTIER_HEAT_PIN 3
#define PELTIER_COOL_PIN 4
#define FAN_PIN 5

OneWire oneWire(TEMP_SENSOR_PIN);
DallasTemperature sensors(&oneWire);

float currentTemp = 0.0;
int heartRate = 0;
bool heating = false;
bool cooling = false;

void setup() {
  Serial.begin(9600);
  sensors.begin();
  
  pinMode(PELTIER_HEAT_PIN, OUTPUT);
  pinMode(PELTIER_COOL_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  
  // Initialize outputs to OFF
  digitalWrite(PELTIER_HEAT_PIN, LOW);
  digitalWrite(PELTIER_COOL_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);
  
  Serial.println("Smart Mouse Arduino Ready");
}

void loop() {
  // Read temperature
  sensors.requestTemperatures();
  currentTemp = sensors.getTempCByIndex(0);
  
  // Read heart rate (simplified - average of analog readings)
  heartRate = readHeartRate();
  
  // Auto temperature control logic
  controlTemperature();
  
  // Send data to Raspberry Pi via Serial
  sendData();
  
  // Check for commands from Raspberry Pi
  checkCommands();
  
  delay(1000);
}

float readHeartRate() {
  // Simplified heart rate reading
  // In real implementation, use proper pulse detection algorithm
  int sensorValue = analogRead(HEART_RATE_PIN);
  // Convert to approximate BPM (this is a placeholder)
  return map(sensorValue, 0, 1023, 60, 120);
}

void controlTemperature() {
  const float TARGET_TEMP = 28.0; // Comfortable temperature in Celsius
  const float THRESHOLD = 2.0;
  
  if (currentTemp < TARGET_TEMP - THRESHOLD) {
    // Too cold - heat
    digitalWrite(PELTIER_HEAT_PIN, HIGH);
    digitalWrite(PELTIER_COOL_PIN, LOW);
    digitalWrite(FAN_PIN, HIGH);
    heating = true;
    cooling = false;
  } else if (currentTemp > TARGET_TEMP + THRESHOLD) {
    // Too hot - cool
    digitalWrite(PELTIER_HEAT_PIN, LOW);
    digitalWrite(PELTIER_COOL_PIN, HIGH);
    digitalWrite(FAN_PIN, HIGH);
    heating = false;
    cooling = true;
  } else {
    // Comfortable - turn off
    digitalWrite(PELTIER_HEAT_PIN, LOW);
    digitalWrite(PELTIER_COOL_PIN, LOW);
    digitalWrite(FAN_PIN, LOW);
    heating = false;
    cooling = false;
  }
}

void sendData() {
  Serial.print("TEMP:");
  Serial.print(currentTemp);
  Serial.print(",HR:");
  Serial.print(heartRate);
  Serial.print(",HEAT:");
  Serial.print(heating ? "1" : "0");
  Serial.print(",COOL:");
  Serial.println(cooling ? "1" : "0");
}

void checkCommands() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    if (command == "HEAT_ON") {
      digitalWrite(PELTIER_HEAT_PIN, HIGH);
      digitalWrite(PELTIER_COOL_PIN, LOW);
      digitalWrite(FAN_PIN, HIGH);
    } else if (command == "COOL_ON") {
      digitalWrite(PELTIER_HEAT_PIN, LOW);
      digitalWrite(PELTIER_COOL_PIN, HIGH);
      digitalWrite(FAN_PIN, HIGH);
    } else if (command == "OFF") {
      digitalWrite(PELTIER_HEAT_PIN, LOW);
      digitalWrite(PELTIER_COOL_PIN, LOW);
      digitalWrite(FAN_PIN, LOW);
    }
  }
}
