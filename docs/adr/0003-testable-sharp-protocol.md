# ADR-0003: Sharp-Protokollencoder auf dem Host testen

- Datum: 2026-11-18
- Status: Angenommen, für Adafruit #4694 konkretisiert

## Entscheidung

Der Prototyp verwendet das Adafruit-Breakout #4694 mit dem Sharp LS027B7DH01.
Der anwendungseigene Framebuffer umfasst 400 × 240 Pixel und 12 000 Bytes.
Innerhalb eines Bytes liegt das linkeste Pixel im MSB. Null steht für Weiß.

Der ESP-IDF-unabhängige Encoder kodiert das Mehrzeilen-Update, Hold und
All Clear anhand der Sharp-Spezifikation LCP-2110015A, Abschnitte 6-5 und 6-6.
Die Ausgabebytes sind für LSB-first-Übertragung vorgesehen. Pro Zeile folgen
auf die 1-basierte Adresse 50 Pixelbytes und ein Dummy-Byte. Nach der letzten
Zeile folgt ein zusätzliches Dummy-Byte. Die Pixelkonvertierung kehrt
Bitreihenfolge und Polarität des Framebuffer-Bytes um. Das Adafruit-Referenz-
programm bestätigt die Panelpolarität Weiß = 1 und Schwarz = 0.

Der Encoder erhält eine gültige, konstante Framebuffer-View, den gewünschten
seriellen VCOM-Pegel und einen vom Aufrufer bereitgestellten Ausgabepuffer.
Bei Erfolg schreibt er genau 12 482 Bytes. Bei falschen Dimensionen, zu
kleiner Kapazität oder überlappenden Puffern bleibt die Ausgabe unverändert.
Der Aufrufer hält beide Puffer für die Dauer des Aufrufs gültig.

## Treiber und Speicher

SharpMemoryLcd verwendet direkt die ESP-IDF-SPI-Master-API. Der Treiber besitzt
das SPI-Device und seinen DMA-Ausgabepuffer, während die Anwendung den
initialisierten SPI-Bus besitzt. Für einen vollständigen Update-Transfer
reserviert der Treiber 12 484 DMA-fähige Bytes inklusive Alignment-Reserve.
Ein zusammenhängender Transfer mit exakt 12 482 Bytes hält SCS über das
gesamte Update aktiv. Hold und All Clear verwenden denselben DMA-Puffer
mit einer Transferlänge von zwei Bytes.
Zeilen- oder Blockpuffer würden weniger RAM brauchen, jedoch kontinuierliches
Takten und durchgehend aktives SCS über mehrere Software-Transfers erfordern.

Die Anwendung initialisiert SPI2 mit DMA und einer Transferkapazität von
12 482 Bytes. Die Prototypverdrahtung verwendet die belegten Anschlüsse des
Adafruit ESP32-S3 Feather.

| Feather | ESP32-S3 GPIO | Funktion |
| --- | --- | --- |
| MO | 35 | SI des Sharp-Displays |
| SCK | 36 | SCLK des Sharp-Displays |
| A5 | 8 | SCS des Sharp-Displays |
| MI | 37 | MISO des gemeinsamen SPI-Busses |

Das Sharp-Display empfängt ausschließlich Daten. Der Treiber liest MI daher
bei keiner Displaytransaktion. Der 2,7-Zoll-Breakout-Schaltplan zeigt einen
Pull-down für EXTMODE und einen Pull-up für DISP. Bei offenen Anschlüssen
arbeitet das Breakout deshalb mit seriellem VCOM und eingeschaltetem Panel.
Für Sleep gilt ADR-0004.

SPI arbeitet im Modus 0, LSB-first, mit aktivem High-SCS und 1 MHz
(Nennfrequenz in Abschnitt 6-3). Die Hardware hält SCS vier SPI-Zyklen
vor und zwei danach aktiv. Prototypmessungen prüfen SCS und SCLK am Panel.

Die Aufrufe laufen in Task-Kontext. Der Aufrufer hält die maximale
Bildrate von 20 Hz und den Bus während der Lebensdauer des Treibers gültig.
Beim Start löscht der Treiber das Display. Im Wachbetrieb prüft sein Timer
alle 25 ms, ob der nächste VCOM-Wechsel fällig ist. Ein erfolgreicher Wechsel
erfolgt frühestens 250 ms nach dem vorigen und wird per Hold oder im nächsten
anstehenden Update übertragen. Beim Abbau wartet der Treiber auf laufende
Timer-Callbacks, bevor er SPI-Gerät und DMA-Puffer freigibt.
Der SPI-Bus muss dafür zeitnah verfügbar sein. Sleep mit eingeschaltetem
Panel benötigt einen gesonderten Nachweis gemäß ADR-0004.

## Validierung

Catch2 prüft die Encoder-Ausgabe mit festen Sollwerten. Timing, Bildlage
und VCOM werden am Prototyp gemessen.

- [Sharp LS027B7DH01, LCP-2110015A](https://cdn-learn.adafruit.com/assets/assets/000/094/215/original/LS027B7DH01_Rev_Jun_2010.pdf)
- [Adafruit-Referenztreiber](https://github.com/adafruit/Adafruit_SHARP_Memory_Display/blob/master/Adafruit_SharpMem.cpp)
- [ESP-IDF 6.1.1 SPI Master für ESP32-S3](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/peripherals/spi_master.html)
- [ESP-IDF 6.1.1 ESP Timer für ESP32-S3](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/system/esp_timer.html)
- [Adafruit 2,7-Zoll-Breakout-Schaltplan](https://github.com/adafruit/Adafruit-Sharp-Memory-Display-PCBs/blob/master/Adafruit%202.7in%20Sharp%20Memory%20Display.sch)
- [Feather-GPIO-Zuordnung](https://github.com/espressif/arduino-esp32/blob/master/variants/adafruit_feather_esp32s3/pins_arduino.h)
