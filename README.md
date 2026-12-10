# Projekt 17 - Porownywanie obrazow

C++ / SFML 3 / ImGui. Dwa obrazy obok siebie, sync zoom/pan, obraz
roznicowy, wycinek ROI, BMP/PNG/JPG.

## Budowanie

```
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j
./ProjektIUiBG
```

Stary sposob (`cd SRC && mkdir -p build && cmake ..`) tez dziala.
Sample sa w `assets/samples/` (po oddaniu tez w `BIN/samples/`).

Test obrazu bez GUI:

```
./build/test_bmp
```

## Dokumentacja i oddanie

Zrodla docs: `docs/*.md`.

```
./packaging/make_pdf.sh   # -> DOC/Dokumentacja_projekt_17.pdf
cmake --build build -j --config Release
cp build/ProjektIUiBG BIN/
./packaging/pack.sh       # -> packaging/17.7z
```

Archiwum oddaniowe (Ultra, DOC/SRC/BIN):

- lokalnie: [`packaging/17.7z`](packaging/17.7z)
- link (mail): https://github.com/Cudakowski/IUiBG_Projekt/raw/main/packaging/17.7z

Mailem idzie tylko link, nie zalacznik.
