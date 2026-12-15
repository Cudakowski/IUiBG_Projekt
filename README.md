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

Zaleznosci (Debian/Ubuntu). ImGui jest juz w `SRC/imgui`. Projekt linkuje
SFML statycznie (`SFML_STATIC`), wiec zwykle budujemy SFML 3 ze zrodel
(patrz nizej), a nie bierzemy `libsfml-dev` z apta (czesto SFML 2 albo shared).

```
sudo apt update
sudo apt install build-essential cmake git \
  libgl1-mesa-dev libxrandr-dev libxcursor-dev libxi-dev \
  libudev-dev libfreetype-dev
```

### Budowanie SFML 3 ze zrodel (statycznie)

Tak bylo robione pod ten projekt. Prefiks install mozesz zmienic
(np. `~/SFML-install` zamiast `/usr/local`):

```
git clone --depth 1 --branch 3.0.2 https://github.com/SFML/SFML.git
cd SFML
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_SHARED_LIBS=OFF \
  -DSFML_BUILD_AUDIO=OFF \
  -DSFML_BUILD_NETWORK=OFF \
  -DCMAKE_INSTALL_PREFIX=/usr/local \
  ..
cmake --build . -j
sudo cmake --install .
```

(Audio/Network wylaczone - projekt ich nie uzywa.)

Jak install poszedl w inne miejsce niz systemowe, przy cmake projektu
podaj `-DSFML_DIR=.../lib/cmake/SFML` (katalog z `SFMLConfig.cmake`),
analogicznie jak na Windowsie.

### Kompilacja projektu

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

## Wszystko naraz (Linux)

Wklej w terminalu bedac w katalogu glownym projektu (tam gdzie ten README).
Buduje SFML 3 statycznie do `~/SFML-install`, potem projekt i odpala binarke:

```
sudo apt update
sudo apt install -y build-essential cmake git \
  libgl1-mesa-dev libxrandr-dev libxcursor-dev libxi-dev \
  libudev-dev libfreetype-dev

git clone --depth 1 --branch 3.0.2 https://github.com/SFML/SFML.git "$HOME/SFML"
cmake -S "$HOME/SFML" -B "$HOME/SFML/build" \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_SHARED_LIBS=OFF \
  -DSFML_BUILD_AUDIO=OFF \
  -DSFML_BUILD_NETWORK=OFF \
  -DCMAKE_INSTALL_PREFIX="$HOME/SFML-install"
cmake --build "$HOME/SFML/build" -j
cmake --install "$HOME/SFML/build"

cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DSFML_DIR="$HOME/SFML-install/lib/cmake/SFML"
cmake --build build -j
./build/ProjektIUiBG
```
