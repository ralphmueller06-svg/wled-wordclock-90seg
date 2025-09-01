#pragma once
#include "wled.h"

// WordClock90SegUsermod
// - Steuert 90 WLED-Segmente entsprechend aktueller Zeit (24h + 60m + 5 feste Wörter + 1 Reserve).
// - Segment-Indexierung (du legst diese Reihenfolge in WLED an):
//   0..23   -> Stunden (1..24)  [Index = Stunde-1 im 24h-Format]
//   24..83  -> Minuten (0..59)  [Index = 24 + Minute]
//   84      -> ES (immer an)
//   85      -> IST (immer an)
//   86      -> UHR (immer an)
//   87      -> UND (1) (immer an)
//   88      -> UND (2) (immer an)
//   89      -> RESERVE (optional, aus)
// Hinweise:
// - Der Usermod setzt die Option "on/off" pro Segment. Farbe/Helligkeit kommen vom globalen WLED-Setup (Primärfarbe).
// - NTP/Zeit muss in WLED konfiguriert sein.

class WordClock90SegUsermod : public Usermod {
private:
  uint32_t lastUpdate = 0;
  int lastMinute = -1;
  int lastHour = -1;
  bool initialized = false;

  // Hilfsfunktion: Segment sicher ein-/ausschalten, wenn vorhanden
  void setSegOn(uint16_t idx, bool on) {
    if (idx >= strip.getMaxSegments()) return;
    Segment& s = strip.getSegment(idx);
    s.setOption(SEG_OPTION_ON, on);
  }

  void allOffExceptFixed() {
    uint16_t maxSeg = strip.getMaxSegments();
    for (uint16_t i = 0; i < maxSeg; i++) {
      // Feste Wörter bleiben an (84..88)
      if (i >= 84 && i <= 88) continue;
      setSegOn(i, false);
    }
    // Feste Wörter einschalten
    setSegOn(84, true); // ES
    setSegOn(85, true); // IST
    setSegOn(86, true); // UHR
    setSegOn(87, true); // UND (1)
    setSegOn(88, true); // UND (2)
  }

  void applyTime(int h24, int m) {
    // Begrenze/Normalisiere
    if (h24 < 0) h24 = 0;
    if (h24 > 23) h24 = h24 % 24;
    if (m < 0) m = 0;
    if (m > 59) m = m % 60;

    // Alles aus (außer feste Wörter)
    allOffExceptFixed();

    // Stunde aktivieren (0..23 -> 0..23)
    setSegOn(h24, true);

    // Minute aktivieren (0..59 -> 24..83)
    setSegOn(24 + m, true);

    // Reserve (89) bleibt aus
  }

public:
  void setup() override {
    initialized = true;
  }

  void loop() override {
    if (!initialized) return;
    // Update höchstens einmal pro Sekunde
    uint32_t nowMs = millis();
    if (nowMs - lastUpdate < 500) return;
    lastUpdate = nowMs;

    // Nutze WLED/TimeLib
    time_t t = now(); // WLED setzt Zeitzone/NTP
    if (t == 0) return; // noch keine Zeit

    int h = hour(t);    // 0..23 (lokal)
    int m = minute(t);  // 0..59

    if (h != lastHour || m != lastMinute) {
      applyTime(h, m);
      lastHour = h;
      lastMinute = m;
    }
  }

  uint16_t getId() override {
    // eine beliebige, nicht-kollidierende ID
    return USERMOD_ID_CUSTOM + 90;
  }

  // Persistenz/JSON-Config optional – nicht benötigt
};