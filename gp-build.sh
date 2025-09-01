#!/usr/bin/env bash
set -e

echo "🔧 Starte Gitpod-Build für WLED WordClock (90 Segmente)"
echo "1) Installiere PlatformIO..."
pipx --version >/dev/null 2>&1 || (python3 -m pip install -U pip pipx && python3 -m pipx ensurepath)
export PATH="$HOME/.local/bin:$PATH"
pipx install platformio || true

echo "2) Klone WLED..."
WLED_VER="v0.14.0"
[ -d WLED ] || git clone --depth 1 --branch "$WLED_VER" https://github.com/Aircoookie/WLED.git

echo "3) Kopiere Usermod..."
mkdir -p WLED/wled00/usermods/wordclock_90seg
cp -v usermod/usermod_wordclock_90seg.h WLED/wled00/usermods/wordclock_90seg/
cp -v usermod/usermod_wordclock_90seg.cpp WLED/wled00/usermods/wordclock_90seg/

echo "4) Patche usermods_list.cpp..."
ULIST="WLED/wled00/usermods_list.cpp"
INCLUDE_LINE='#include "usermods/wordclock_90seg/usermod_wordclock_90seg.h"'
REGISTER_LINE='usermods.add(new WordClock90SegUsermod());'

if ! grep -q 'wordclock_90seg' "$ULIST"; then
  # Füge Include ganz oben nach den bestehenden Includes ein
  sed -i '1 a #include "usermods/wordclock_90seg/usermod_wordclock_90seg.h"' "$ULIST"
  # Füge Registrierung in registerUsermods() hinzu
  # Wir suchen nach der Zeile "void registerUsermods() {" und hängen danach die Registrierung an.
  awk '
    /void registerUsermods\(\) \{/ && !done {
      print;
      print "  usermods.add(new WordClock90SegUsermod());";
      done=1;
      next
    }
    { print }
  ' "$ULIST" > "$ULIST.tmp" && mv "$ULIST.tmp" "$ULIST"
fi

echo "5) Baue Firmware (esp32dev)..."
cd WLED
platformio run -e esp32dev

echo "✅ Build abgeschlossen. Firmware unter: WLED/.pio/build/esp32dev/firmware.bin (relativ zum Repo-Root)"