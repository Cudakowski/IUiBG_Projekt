# Interfejsy Projekt 17 - Porownywanie obrazów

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
Sample sa w `assets/samples/`.

Test obrazu bez GUI:

```
./build/test_bmp
```
