# WLED WordClock (90 Segments) — One‑Click Gitpod Build

Dieses Repo baut dir automatisch eine **WLED ESP32 Firmware (.bin)** mit einem **Usermod für eine Wortuhr mit 90 Segmenten** – ideal für DIG UNO V3 (ESP32, WLAN, ohne USB).  
Du brauchst **keine Programmiererfahrung**. Ergebnis: **fertige .bin** zum **OTA Upload** im WLED Webinterface.

## Funktionsprinzip (dein Setup)
- **90 Segmente** in WLED (über das Web-UI anlegen und in der Reihenfolge unten indexieren).
- **Segment 0–23:** Stundenwörter (24 Stück, 1–24).
- **Segment 24–83:** Minutenwörter (60 Stück, 0–59, wobei 0 = volle Minute).
- **Segment 84:** „ES“ (dauerhaft an)
- **Segment 85:** „IST“ (dauerhaft an)
- **Segment 86:** „UHR“ (dauerhaft an)
- **Segment 87:** „UND“ (Variante 1, dauerhaft an)
- **Segment 88:** „UND“ (Variante 2, dauerhaft an)
- **Segment 89:** Reserve (optional, ungenutzt)

> Wichtig: Jedes **Wort** ist ein **Segment** (du ordnest im WLED UI jedem Segment die passenden LEDs/Buchstaben zu).
> Der Usermod steuert nur **welche Segmente** an/aus sind – er berechnet keine Buchstabenpositionen.

## Anzeige-Logik
- NTP/Zeit von WLED wird verwendet (Zeitzone/NTC in WLED einstellen).
- Pro Minute wird genau **ein Minuten-Segment** aktiv (Index = 24 + aktuelle Minute).
- Pro Stunde wird genau **ein Stunden-Segment** aktiv (Index = aktuelle Stunde − 1, im Bereich 0–23, 24h-Modus).
- „ES“, „IST“, „UHR“, beide „UND“ sind **immer an**.
- Farben: aktivierte Segmente nutzen **Primärfarbe** (Color Slot 0) der WLED-Instanz.

> Wenn du 12h möchtest, stell das im Code um (siehe Kommentar im Usermod) oder rechne die Stunden-Segmente entsprechend.

## Ein‑Klick‑Build (Gitpod)
1. **Dieses Repo auf GitHub hochladen** (neues Repo erstellen, Dateien hier hochladen).
2. **Gitpod öffnen:**  
   `https://gitpod.io/#https://github.com/<DEIN-USER>/<DEIN-REPO>`
3. Gitpod baut automatisch. Am Ende findest du die Firmware:
   `WLED/.pio/build/esp32dev/firmware.bin`
4. In WLED **OTA Upload** nutzen und die `.bin` einspielen.

## WLED Segmente anlegen
- Lege in WLED genau **90 Segmente** an und gib ihnen **exakt die oben genannte Reihenfolge/Indizes**.
- Jedes Segment umfasst die LEDs für **genau ein Wort** (z. B. „EINS“, „ZWEI“, …, „FUENFZIG“, „ES“, „IST“, „UHR“, „UND“ …).
- Sonderfall Schreibweise:  
  - „ZWOELF“ (statt „ZWÖLF“)  
  - Minuten 1–59 verwenden Umlaute als **UE/OE/AE**, also „FUENF“, „DREISSIG“ ohne „ß“ usw.

## Kompatibilität
- Getestet für WLED **0.14.x** / **ESP32** (`esp32dev` Environment).
- Läuft auf DIG UNO V3 (ESP32). 90 Segmente sind absolut unkritisch für die Performance.

---

## Dev‑Details

### Ordnerstruktur
- `gp-build.sh` — Gitpod Build-Skript (clont WLED, injiziert Usermod, patched usermods_list.cpp, baut .bin)
- `.gitpod.yml` — startet den Build automatisch beim Öffnen in Gitpod
- `usermod/usermod_wordclock_90seg.h` — Header für das Usermod
- `usermod/usermod_wordclock_90seg.cpp` — Implementierung

### Was macht das Build-Skript?
- Klont **WLED v0.14.0** (kannst Version in `gp-build.sh` ändern).
- Kopiert den Usermod in `WLED/wled00/usermods/wordclock_90seg/`.
- Patcht `WLED/wled00/usermods_list.cpp`, um das Usermod zu registrieren.
- Führt `pio run -e esp32dev` aus (PlatformIO).

### Farblogik
- Der Usermod schaltet Segmente an/aus. Die tatsächliche Farbe/Intensität kommt aus WLED (Primärfarbe).
- Du kannst z. B. eine **einfarbige Palette** wählen. Effekte werden für die gesteuerten Segmente i. d. R. nicht genutzt.

### Hinweise
- Stelle **NTP/Zeitzone** in WLED korrekt ein (WLED Web → Time & Macro).
- Wenn NTP noch nicht synchron ist, werden Segmente nicht gewechselt, bis die Zeit anliegt.

Viel Erfolg! 🙌