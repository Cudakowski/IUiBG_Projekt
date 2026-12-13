# Interfejsy Projekt 17 - Porownywanie obrazów

C++ / SFML 3 / ImGui. Dwa obrazy obok siebie, sync zoom/pan, obraz
roznicowy, wycinek ROI, BMP/PNG/JPG.

## Budowanie dla windows

```
mkdir build
cd ./build
cmake -DCMAKE_BUILD_TYPE=Release -DSFML_DIR="SFMLConfig_path" ..
```
gdzie SFMLConfig_path to ścieżka do katalogu z plikiem SFMLConfig.cmake ze statycznej biblioteki SFML (wersja install) np. "C:\SFML\SFML-install\lib\cmake\SFML"
```
cmake --build . --config Release
./Release/ProjektIUiBG.exe
```

Sample sa w `assets/samples/`.

Test obrazu bez GUI:

```
./Release/test_bmp.exe
```


## Budowanie dla linux

```
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . -j
./ProjektIUiBG
```

Stary sposob (`cd SRC && mkdir -p build && cmake ..`) tez dziala.

Test obrazu bez GUI:

```
./build/test_bmp
```
