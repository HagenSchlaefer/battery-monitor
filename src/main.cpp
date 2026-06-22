#include <Arduino.h>

const int switchPin = 4; // Beispiel-Pin für ESP32Out
const int analogPin = 27; // Beispiel-Pin für ESP32In

void setup() {
  analogSetAttenuation(ADC_0db); // Erlaubt Messungen bis ca. 1.1V am Pin, perfekt für die Spannungsteiler-Schaltung
  pinMode(analogPin, INPUT);

  pinMode(switchPin, OUTPUT);
  digitalWrite(switchPin, LOW); // Standardmäßig aus
  Serial.begin(115200);
}

void loop() {
  // 1. Schalter einschalten
  digitalWrite(switchPin, HIGH);
  
  // 2. Etwas Zeit zum Einschwingen geben (10 ms ist super sicher)
  delay(10); 
  
  // 3. Oversampling: 32 Messungen machen und aufaddieren
  long adcSum = 0;
  const int samples = 32;
  
  for (int i = 0; i < samples; i++) {
    adcSum += analogRead(analogPin);
    delayMicroseconds(50); // Ganz kurze Pause zwischen den Messungen
  }
  
  // Durchschnitt berechnen
  float rawADC = (float)adcSum / samples;
  
  // 4. Schalter sofort wieder ausmachen, um Strom zu sparen
  digitalWrite(switchPin, LOW);
  
  // Umrechnung in Spannung am Pin (1.1V / 4095)
  float voltageIn = (rawADC * 1.1) / 4095.0;
  
  // Umrechnung auf die echte Batteriespannung
  // Wenn deine Werte jetzt noch leicht daneben liegen, kannst du die 3.1276 
  // minimal anpassen (kalibrieren), bis es exakt mit deinem Multimeter übereinstimmt!
  float batteryVoltage = voltageIn * 10.55; // 11 ist der Faktor aus deinem Spannungsteiler (10k + 1k) but 10.55 ist der kalibrierte Faktor für genauere Messungen  
  
  Serial.print("Batteriespannung: ");
  Serial.println(batteryVoltage, 2); // Zeigt 2 Nachkommastellen an
  
  delay(10000); 
}