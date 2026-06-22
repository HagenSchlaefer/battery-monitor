# Projekt: battery-monitor

## 1. Einleitung
### a. Projektname
battery-monitor

### b. Schematische Zeichnung des Systems
*(Hier ist die schematische Zeichnung bzw. das Systemdiagramm einzufügen, z. B. als Bild-Link)*

### c. Projektkurzbeschreibung
Der "battery-monitor" ist ein Gerät zur Messung der aktuellen Spannung von Batterien bis zu 10V. Anhand der Nennspannung der vollgeladenen Batterie wird der prozentuale Füllstand abgeschätzt. Die Werte (Spannung und Füllstand) werden auf einem OLED-Display angezeigt. Die Steuerung und Parametrierung erfolgt über einen Drehgeber (Menüsteuerung), wodurch auch verschiedene Batterietypen gemessen werden können. Eine RGB-LED visualisiert den Ladezustand farblich (grün, gelb, rot). Zusätzlich können über die serielle Schnittstelle Parameter geschrieben sowie Spannungs- und Füllstandswerte an den seriellen Monitor gesendet werden. Die eigentliche Messung erfolgt über einen Analogeingang, der über einen Spannungsteiler mit Sicherung, Zener-Diode und klassischer Diode geschützt ist.

## 2. Hardware-Entwurf
### a. Bauteilübersicht
Siehe separate [Stückliste](Stueckliste.md).

### b. Schematische Zeichnung des Hardware-Aufbaus mit Pin-Belegung
Siehe separate [Pinbelegung](Pinbelegung.md).

### c. Verweise auf die Schaltpläne der Bauteile
*(Hier können Links zu Datenblättern eingefügt werden, z.B. für das OLED, den Drehgeber, etc.)*

### d. Schaltplan
*(Hier ist der Schaltplan z.B. aus KiCad, Fritzing oder LTspice einzufügen)*

## 3. Anforderungsanalyse
Siehe separate [User Stories](User_Stories.md).

## 4. Softwareentwurf
### a. Zustandsdiagramme
*(Zustandsdiagramm für Menüsteuerung und RGB-Status hier einfügen)*

### b. Entscheidungstabellen
*(Entscheidungstabellen für Zustandsübergänge hier einfügen)*

### c. Protokollentwicklung mit Abstrakte Syntax und Transfersyntax
*(Beschreibung des seriellen Protokolls für Lese-/Schreibvorgänge)*

### d. Verzeichnis- und Dateiübersicht, Abhängigkeiten
Das Projekt wird mit PlatformIO in GitLab verwaltet und folgt der Standard-Struktur:
```
battery-monitor/
├── .gitlab-ci.yml        # GitLab CI/CD Konfiguration
├── platformio.ini        # PlatformIO Konfigurationsdatei
├── lib/                  # Lokale Bibliotheken
├── include/              # Header-Dateien (.h)
├── src/                  # Quellcode (.cpp)
│   └── main.cpp
├── test/                 # Unit-Tests
└── docs/                 # Projektdokumentation (diese Dateien)
```

### e. Liste benutzter Bibliotheken
- Wire.h (I2C für OLED)
- Adafruit_GFX / Adafruit_SSD1306 oder U8g2 (für OLED-Display)
- Encoder Bibliothek (für den Drehgeber)

## 5. Fazit, Testergebnisse
*(Wird nach der Implementierung und Testphase ergänzt)*
