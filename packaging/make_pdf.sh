#!/usr/bin/env bash
# skleja docs/*.md do jednego PDF w DOC/
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DOCS="${ROOT}/docs"
OUT_DIR="${ROOT}/DOC"
STAGE="${ROOT}/packaging/_pdf_stage"
HTML="${STAGE}/dokumentacja.html"
PDF="${OUT_DIR}/Dokumentacja_projekt_17.pdf"

rm -rf "$STAGE"
mkdir -p "$STAGE" "$OUT_DIR"

ORDER=(
  1_3_tytul_opis_zalozenia.md
  4a_4b_dane_wejsciowe_wyjsciowe.md
  4c_struktury_obraz.md
  4d_interfejs_uzytkownika.md
  4e_wyodrebnienie_zadan.md
  4f_wybor_narzedzi.md
  5_podzial_pracy.md
  6_algorytmy_io_diff.md
  6_algorytmy_zoom_roi.md
  7_kodowanie_image.md
  7_kodowanie_app.md
  8_testy_obraz.md
  8_testy_e2e.md
  9_wdrozenie_wnioski.md
)

{
  echo '<!DOCTYPE html><html lang="pl"><head><meta charset="utf-8">'
  echo '<title>Projekt 17 - Porownywanie obrazow</title>'
  echo '<style>
body { font-family: DejaVu Sans, Liberation Sans, sans-serif; font-size: 11pt; line-height: 1.35; max-width: 48em; margin: 2em auto; }
h1 { font-size: 16pt; margin-top: 1.6em; page-break-before: always; }
h1:first-of-type { page-break-before: avoid; }
h2 { font-size: 13pt; margin-top: 1.2em; }
h3 { font-size: 12pt; }
pre, code { font-family: DejaVu Sans Mono, Liberation Mono, monospace; font-size: 10pt; }
pre { background: #f3f3f3; padding: 0.6em; white-space: pre-wrap; }
p, li { text-align: justify; }
ul { padding-left: 1.4em; }
img.screen { max-width: 100%; margin: 0.8em 0; border: 1px solid #ccc; }
</style></head><body>'
} > "$HTML"

for f in "${ORDER[@]}"; do
  src="${DOCS}/${f}"
  if [[ ! -f "$src" ]]; then
    echo "brak $src" >&2
    exit 1
  fi
  # proste md -> html (naglowki, listy, code fence, akapity)
  python3 - "$src" >> "$HTML" <<'PY'
import sys, html, re
path = sys.argv[1]
text = open(path, encoding="utf-8").read().splitlines()
i = 0
in_code = False
paras = []

def flush_para(buf):
    if not buf:
        return
    line = " ".join(buf)
    line = html.escape(line)
    line = re.sub(r"`([^`]+)`", r"<code>\1</code>", line)
    print(f"<p>{line}</p>")

buf = []
while i < len(text):
    line = text[i]
    if line.startswith("```"):
        flush_para(buf); buf = []
        if not in_code:
            in_code = True
            print("<pre>")
        else:
            in_code = False
            print("</pre>")
        i += 1
        continue
    if in_code:
        print(html.escape(line))
        i += 1
        continue
    if line.startswith("# "):
        flush_para(buf); buf = []
        print(f"<h1>{html.escape(line[2:].strip())}</h1>")
    elif line.startswith("## "):
        flush_para(buf); buf = []
        print(f"<h2>{html.escape(line[3:].strip())}</h2>")
    elif line.startswith("### "):
        flush_para(buf); buf = []
        print(f"<h3>{html.escape(line[4:].strip())}</h3>")
    elif line.startswith("- "):
        flush_para(buf); buf = []
        # zbierz liste
        print("<ul>")
        while i < len(text) and text[i].startswith("- "):
            item = html.escape(text[i][2:].strip())
            item = re.sub(r"`([^`]+)`", r"<code>\1</code>", item)
            print(f"<li>{item}</li>")
            i += 1
        print("</ul>")
        continue
    elif not line.strip():
        flush_para(buf); buf = []
    else:
        buf.append(line.strip())
    i += 1
flush_para(buf)
PY
done

# zrzuty ekranu jesli sa
if compgen -G "${DOCS}/screens/*.png" > /dev/null; then
  echo '<h1>Zrzuty ekranu</h1>' >> "$HTML"
  for img in "${DOCS}/screens/"*.png; do
    base=$(basename "$img")
    cp "$img" "$STAGE/$base"
    echo "<p><img class=\"screen\" src=\"$base\" alt=\"$base\"></p>" >> "$HTML"
  done
fi

echo '</body></html>' >> "$HTML"

# LibreOffice -> PDF
cd "$STAGE"
libreoffice --headless --convert-to pdf --outdir "$OUT_DIR" "$(basename "$HTML")" >/dev/null

# LO nazywa plik jak html
if [[ -f "${OUT_DIR}/dokumentacja.pdf" ]]; then
  mv -f "${OUT_DIR}/dokumentacja.pdf" "$PDF"
fi

rm -rf "$STAGE"

if [[ ! -f "$PDF" ]]; then
  echo "nie powstalo $PDF" >&2
  exit 1
fi
echo "ok: $PDF"
