#include <Arduino.h>

const int switchPin = 2; // Beispiel-Pin für ESP32Out
const int analogPin = 0; // Beispiel-Pin für ESP32In

void setup() {
  pinMode(switchPin, OUTPUT);
  digitalWrite(switchPin, LOW); // Standardmäßig aus
  Serial.begin(115200);
}

void loop() {
  // 1. Schalter einschalten
  digitalWrite(switchPin, HIGH);
  
  // 2. Kurz warten, bis der 1nF Kondensator geladen ist (Simulation zeigt < 0.2ms, 1-2ms sind super sicher)
  delay(2); 
  
  // 3. Spannung messen
  int rawADC = analogRead(analogPin);
  float voltageIn = (rawADC * 3.3) / 4095.0;
  
  // Umrechnung zurück auf die Batteriespannung (Teilerfaktor: (100k + 47k) / 47k = 3.127)
  float batteryVoltage = voltageIn * 3.1276; 
  
  // 4. Schalter sofort wieder ausmachen, um Strom zu sparen
  digitalWrite(switchPin, LOW);
  
  Serial.print("Batteriespannung: ");
  Serial.println(batteryVoltage);
  
  // Warte z.B. 10 Sekunden bis zur nächsten Messung
  delay(10000); 
}