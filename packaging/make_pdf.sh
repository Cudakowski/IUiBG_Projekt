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
mkdir -p "$STAGE/screens"
if compgen -G "${DOCS}/screens/*" > /dev/null; then
  cp -f "${DOCS}/screens/"* "$STAGE/screens/" 2>/dev/null || true
fi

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
  7_kodowanie_view.md
  7_kodowanie_app.md
  8_testy_obraz.md
  8_testy_view.md
  8_testy_e2e.md
  9_wdrozenie_wnioski.md
)

{
  echo '<!DOCTYPE html><html lang="pl"><head><meta charset="utf-8">'
  echo '<title>Projekt 17 - Porownywanie obrazow</title>'
  echo '<style>
@page { size: A4; margin: 2cm; }
body {
  font-family: "Liberation Serif", "DejaVu Serif", Times, serif;
  font-size: 11pt;
  line-height: 1.4;
  color: #111;
  max-width: 46em;
  margin: 0 auto;
}
h1 {
  font-family: "Liberation Sans", "DejaVu Sans", sans-serif;
  font-size: 14pt;
  margin: 1.1em 0 0.45em;
  page-break-after: avoid;
}
h2 {
  font-family: "Liberation Sans", "DejaVu Sans", sans-serif;
  font-size: 12pt;
  margin: 0.9em 0 0.35em;
  page-break-after: avoid;
}
h3 { font-size: 11pt; margin: 0.7em 0 0.3em; }
p { margin: 0.35em 0; text-align: justify; orphans: 2; widows: 2; }
ul { margin: 0.3em 0 0.5em 1.2em; padding: 0; }
li { margin: 0.15em 0; }
pre, code {
  font-family: "Liberation Mono", "DejaVu Sans Mono", monospace;
  font-size: 9.5pt;
}
pre {
  background: #f5f5f5;
  border: 1px solid #ddd;
  padding: 0.5em 0.7em;
  white-space: pre-wrap;
  page-break-inside: avoid;
}
figure {
  margin: 0.6em 0 0.8em;
  text-align: center;
  page-break-inside: avoid;
}
figure img {
  max-width: 85%;
  max-height: 7.5cm;
  height: auto;
  border: 1px solid #bbb;
}
figcaption {
  font-family: "Liberation Sans", "DejaVu Sans", sans-serif;
  font-size: 9.5pt;
  font-style: italic;
  margin-top: 0.25em;
  text-align: center;
  page-break-before: avoid;
}
</style></head><body>'
} > "$HTML"

for f in "${ORDER[@]}"; do
  src="${DOCS}/${f}"
  if [[ ! -f "$src" ]]; then
    echo "brak $src" >&2
    exit 1
  fi
  python3 - "$src" "$STAGE" >> "$HTML" <<'PY'
import sys, html, re, os
path, stage = sys.argv[1], sys.argv[2]
text = open(path, encoding="utf-8").read().splitlines()
i = 0
in_code = False

def flush_para(buf):
    if not buf:
        return
    line = " ".join(buf)
    line = html.escape(line)
    line = re.sub(r"`([^`]+)`", r"<code>\1</code>", line)
    print(f"<p>{line}</p>")

img_re = re.compile(r'^!\[([^\]]*)\]\(([^)]+)\)\s*$')

buf = []
while i < len(text):
    line = text[i]
    m = img_re.match(line.strip())
    if m and not in_code:
        flush_para(buf); buf = []
        alt, src = m.group(1), m.group(2)
        # sciezka wzgl. docs/
        rel = src
        if rel.startswith("screens/"):
            rel = rel
        print(f'<figure><img src="{html.escape(rel)}" alt="{html.escape(alt)}">')
        if alt.strip():
            print(f'<figcaption>{html.escape(alt)}</figcaption>')
        print('</figure>')
        i += 1
        continue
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

echo '</body></html>' >> "$HTML"

cd "$STAGE"
libreoffice --headless --convert-to pdf --outdir "$OUT_DIR" "$(basename "$HTML")" >/dev/null

if [[ -f "${OUT_DIR}/dokumentacja.pdf" ]]; then
  mv -f "${OUT_DIR}/dokumentacja.pdf" "$PDF"
fi

rm -rf "$STAGE"

if [[ ! -f "$PDF" ]]; then
  echo "nie powstalo $PDF" >&2
  exit 1
fi

pages=$(pdfinfo "$PDF" 2>/dev/null | awk '/Pages:/ {print $2}')
echo "ok: $PDF (${pages:-?} stron)"
