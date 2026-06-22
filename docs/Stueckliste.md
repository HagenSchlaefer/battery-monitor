# Stückliste (Bauteilübersicht)

Diese Übersicht beinhaltet die Hardware-Komponenten für den `battery-monitor`.

## Eingabe (Input)
- **Drehgeber (Rotary Encoder)**: Zur Menüsteuerung (inklusive Taster-Funktion).
- **Spannungsteiler-Widerstände**: Zur Reduzierung der bis zu 10V Batteriespannung auf den verträglichen Messbereich des Mikrocontrollers (z. B. 5V oder 3.3V). *(Gemäß Bild).*

## Schutzschaltung (Spannungsteiler & Messkreis)
- **Sicherung (Fuse)**: Schützt den Messstromkreis vor Überstrom (z.B. im Kurzschlussfall).
- **Klassische Diode (z. B. 1N4007)**: Verpolungsschutz, verhindert Schäden durch falsch herum angeschlossene Batterien.
- **Zener-Diode**: Dient als Überspannungsschutz für den Analog-Pin des Mikrocontrollers (begrenzt die Spannung am Pin auf z.B. 5,1V oder 3,3V, je nach ADC).

## Ausgabe (Output)
- **OLED-Display (z. B. SSD1306, I2C)**: Zur textuellen und graphischen Anzeige von Spannung, Füllstand (%) und dem Menü.
- **RGB-LED**: Zur optischen Anzeige der Ladezustände (Grün = voll, Gelb = mittel, Rot = leer).
- **Vorwiderstände für RGB-LED**: Zur Strombegrenzung für die einzelnen Farbkanäle.

## Verarbeitung & Sonstiges
- **Mikrocontroller**: z.B. Arduino Nano, Arduino Uno oder ESP32 (verantwortlich für Steuerung, Messung und serielle Kommunikation).
- **Platine/Breadboard**: Als Träger für den Schaltungsaufbau.
- **Kabel / Jumper-Wire**: Zur Verdrahtung.
