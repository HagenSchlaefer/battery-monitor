# Pinbelegung

*(Hinweis: Die exakten Pin-Nummern müssen je nach verwendetem Mikrocontroller, z.B. Arduino Uno oder ESP32, in der Tabelle angepasst werden. Dies ist ein beispielhafter Entwurf für einen Arduino.)*

| Komponente       | GPIO-Typ   | Pin-Nummer | Funktion                                         |
|------------------|------------|------------|--------------------------------------------------|
| **Spannungsteiler** | Analog In  | A0         | Einlesen der skalierten Batteriespannung         |
| **OLED-Display** | Digital    | A4 (SDA)   | I2C Datenleitung                                 |
| **OLED-Display** | Digital    | A5 (SCL)   | I2C Taktleitung                                  |
| **Drehgeber** | Digital In | 2          | Encoder Signal A (CLK - mit Interrupt)           |
| **Drehgeber** | Digital In | 3          | Encoder Signal B (DT - mit Interrupt)            |
| **Drehgeber** | Digital In | 4          | Encoder Taster (SW)                              |
| **RGB-LED (Rot)**| Digital Out| 9          | PWM-Steuerung der Farbe Rot                      |
| **RGB-LED (Grün)**| Digital Out| 10         | PWM-Steuerung der Farbe Grün                     |
| **RGB-LED (Blau)**| Digital Out| 11         | PWM-Steuerung der Farbe Blau (falls benötigt)    |
