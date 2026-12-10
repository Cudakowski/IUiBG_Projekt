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

# zrodla (bez build/ i binarek)
rsync -a \
  --exclude 'build/' \
  --exclude 'Build/' \
  --exclude 'build-*/' \
  --exclude '*.o' \
  --exclude 'ProjektIUiBG' \
  --exclude 'test_bmp' \
  "${ROOT}/SRC/" "$STAGE/SRC/"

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
