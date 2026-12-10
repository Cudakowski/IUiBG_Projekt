# 7. Kodowanie (moduł App)

App siedzi w `SRC/include/app/app.h` i `SRC/src/app/app.cpp`. Naglowek
ma tylko `runApp()` - cala petla okna jest w cpp. `main.cpp` tylko to
woła.

`runApp` zaklada okno SFML 1280x720, odpala ImGui-SFML i trzyma lokalnie:
`Viewport`, dwa `ImageBuffer` (lewy/prawy), flagi czy cos jest wczytane,
string statusu i wartosc suwaka zoomu.

Petla:
1. zdarzenia SFML ida do ImGui i do `viewport.handleEvent` (tylko obszar
   pod menu/toolbar/status),
2. rysuje sie menu Plik/Widok i pasek z suwakiem,
3. obslugiwane sa dialogi ImGuiFileDialog (otwarcie/zapis),
4. `viewport.render` w srodku okna, na dole pasek statusu,
5. `ImGui::SFML::Render` + `display`.

Przy otwarciu pliku: `loadImage` -> `viewport.setLeftImage` /
`setRightImage`. Jak ktorekolwiek zwroci false, status dostaje komunikat,
stary buffer zostaje.

Przy zapisie roznicy: `diff(left, right)` i jak wynik niepusty to
`saveBmp`. Przy ROI: `getRoiInImagePixels()` + `cropStitch` + `saveBmp`.

Obszar roboczy licza helpery `menuBarH` / `toolBarH` / `statusBarH` /
`contentArea`, zeby viewport nie nachodzil na paski ImGui. Info o roznych
rozmiarach dokleja `sizeHint` na statusie.

App nie parsuje BMP ani nie liczy zoomu - tylko woła API ImageCore
i Viewportu. CMake linkuje `app.cpp` razem z `image.cpp` i `view.cpp`
do jednego `ProjektIUiBG`.
