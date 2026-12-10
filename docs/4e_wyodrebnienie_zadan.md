# 4. Analiza projektu

## e) Wyodrebnienie i zdefiniowanie zadan

Program dzielimy na trzy kawalki, zeby kazdy mogl robic swoja czesc
bez wgrzebywania sie w cudzy kod. Moduly lacza sie przez proste struktury
(`ImageBuffer`, `ViewState`) i kilka funkcji / metod - App tylko to woła,
nie parsuje BMP ani nie liczy zoomu sama.

ImageCore (`SRC/include/image`, `SRC/src/image`) - Emilia. Wczytanie
i zapis obrazu (BMP, potem tez PNG/JPG), trzymanie pikseli w `ImageBuffer`
(szerokosc, wysokosc, tablica RGBA). Obraz roznicowy `|R|,|G|,|B|`.
Wyciecie tego samego prostokata z obu zdjec i sklejenie ich obok siebie
do jednego BMP (`cropStitch`). Ten modul nie wie nic o oknie ani myszy.

Viewport (`SRC/include/view`, `SRC/src/view`) - Wojciech Osowski. Dwa
obrazy obok siebie z pionowa kreska, wspolny zoom (skokowy i plynny),
wspolne przesuwanie, skala wzgledna przy roznych rozmiarach zdjec.
Zaznaczenie prostokata (ROI) prawym przyciskiem i przeliczenie go na
piksele obrazu pod `cropStitch`. Dostaje gotowe buffery, sam ich nie
wczytuje z dysku.

App (`SRC/include/app`, `SRC/src/app`) - Krzysztof. Okno SFML + ImGui,
menu Plik/Widok, dialogi otwierania i zapisu, pasek ze suwakiem zoomu,
pasek statusu (m.in. komunikat o roznych rozmiarach). Składa reszte:
po wyborze pliku woła `loadImage` i wrzuca buffer do Viewportu; przy
zapisie roznicy woła `diff` + `saveBmp`; przy zapisie wycinka bierze
ROI z Viewportu i woła `cropStitch`. Tu tez CMake, README i skladanie
dokumentacji / archiwum oddaniowego.

Dzieki temu ImageCore da sie testowac bez GUI (`test_bmp`), a Viewport
bez dialogow plikow. Konflikty w gicie sa rzadkie, bo kazdy siedzi
w swoim katalogu.
