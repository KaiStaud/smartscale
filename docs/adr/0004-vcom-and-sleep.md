# ADR-0004: VCOM-Strategie und Verhalten im Sleep

- Datum: 2026-11-18
- Status: VCOM im Wachbetrieb implementiert. Sleep und Hardwarefreigabe offen.
- Herkunft: [Quellenübersicht](README.md), jüngster Display-Entwurf

## Kontext

Der bisherige Entwurf nennt VCOM als kritische modellabhängige Anforderung.
Eine notwendige Umschaltung muss auch bei unverändertem Bild und den
vorgesehenen Sleep-Zuständen gewährleistet sein. [ADR-0003](0003-testable-sharp-protocol.md)
beschreibt das bestätigte Panel und die Schaltung mit serieller VCOM-Steuerung
im Wachbetrieb. Die geforderten Sleep-Modi sind noch offen.

## Feststehende Architekturvorgabe

Die Erfüllung der VCOM-Anforderung darf nicht von der Häufigkeit von
UI-Aufrufen an `present()` abhängen. Die Verantwortung liegt auf Treiber- und
Hardwareintegrationsseite, nicht in Graphics oder der UI.

Diese Vorgabe entscheidet noch nicht, welche Hardware oder Software die
Umschaltung ausführt. Ein periodischer Task allein ist kein Nachweis für
Funktion im Sleep. Keine Frequenz oder zulässige Unterbrechungszeit annehmen.

## Offene Alternativen für Sleep

- Externe Signalerzeugung über einen dafür vorgesehenen Displayeingang,
  soweit Modell und Beschaltung dies unterstützen.
- Ein geeigneter Hardware-Timing-Pfad des Systems, sofern dessen Funktion in
  allen geforderten Betriebszuständen nachgewiesen ist.
- Umschaltung über Display-Kommandos mit unabhängigem Zeitplan, sofern Modell
  und Energie-/Sleep-Anforderungen dies zulassen.

Für Sleep ist keine dieser Alternativen ausgewählt. Auch Abschalten des Displays
im Sleep wäre eine neue Produkt- und Hardwareentscheidung samt definiertem
Abschalt-/Wiederanlaufablauf, keine stillschweigende VCOM-Lösung.

## Zum Schließen erforderlich

| Fehlender Nachweis | Zu klärender Inhalt |
| --- | --- |
| Produktverhalten | Anzeigeinhalt und Versorgung während Idle, Light Sleep und Deep Sleep |
| System | Tatsächlich geforderte Sleep-Modi und verfügbare Zeit-/Signalquellen |
| Lebenszyklus | Start, Transferfehler, Sleep-Eintritt, Wakeup und Abschalten |
| Validierung | Messung des relevanten Signals in allen geforderten Zuständen |

## Konsequenzen und Abschlusskriterium

Die Firmware hält VCOM im Wachbetrieb durch periodische Hold-Kommandos und
fällige Umschaltungen in Bildupdates aktiv. Messungen beim unveränderten Bild
und die VCOM-Strategie für Sleep bleiben offen.

Ein Folge-ADR muss die gewählte Alternative mit Quellen, Schaltungsbezug,
Timingbudget, Fehlerverhalten, Energieauswirkung und Messergebnissen begründen.
Ein erfolgreicher Bildtransfer allein schließt diese ADR nicht.
