#!/usr/bin/env bash
# sklada 17.7z (Ultra) z DOC/, SRC/, BIN/
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="${ROOT}/packaging/17.7z"
STAGE="${ROOT}/packaging/_stage"

rm -rf "$STAGE"
mkdir -p "$STAGE/DOC" "$STAGE/SRC" "$STAGE/BIN"

# PDF dokumentacji
if compgen -G "${ROOT}/DOC/"*.pdf > /dev/null; then
  cp "${ROOT}/DOC/"*.pdf "$STAGE/DOC/"
else
  echo "brak PDF w DOC/ - wrzuc przed pakowaniem" >&2
  exit 1
fi

# zrodla (bez build/, binarek i smieci z labow)
mkdir -p "$STAGE/SRC"
cp -a "${ROOT}/SRC/." "$STAGE/SRC/"
rm -rf "$STAGE/SRC/build" "$STAGE/SRC/Build"
find "$STAGE/SRC" -type f \( -name '*.o' -o -name 'ProjektIUiBG' -o -name 'test_bmp' -o -name 'imgui.ini' \) -delete

# sample do szybkiego sprawdzenia (bez smieci z test_bmp)
if [[ -d "${ROOT}/assets/samples" ]]; then
  mkdir -p "$STAGE/BIN/samples"
  for f in "${ROOT}/assets/samples/"*; do
    base=$(basename "$f")
    case "$base" in
      _tmp_*) continue ;;
    esac
    [[ -f "$f" ]] && cp -f "$f" "$STAGE/BIN/samples/"
  done
fi

# binarka Release
BIN=""
for cand in \
  "${ROOT}/BIN/ProjektIUiBG" \
  "${ROOT}/build/ProjektIUiBG" \
  "${ROOT}/SRC/build/ProjektIUiBG"
do
  if [[ -x "$cand" ]]; then
    BIN="$cand"
    break
  fi
done

if [[ -z "$BIN" ]]; then
  echo "brak binarki ProjektIUiBG (zrob Release i wrzuc do BIN/)" >&2
  exit 1
fi
cp "$BIN" "$STAGE/BIN/"

rm -f "$OUT"
(
  cd "$STAGE"
  7z a -t7z -mx=9 "$OUT" DOC SRC BIN
)

rm -rf "$STAGE"
echo "ok: $OUT"
