# 6. Opracowanie i opis niezbędnych algorytmów

## Wczytywanie / zapis

`loadImage` woła `sf::Image::loadFromFile`, kopiuje rozmiar i RGBA do
`ImageBuffer`. `saveImage` robi odwrotnie; format bierze z rozszerzenia
(`.bmp` / `.png` / `.jpg`). Pusta ścieżka albo zły plik = `false`.
`loadBmp`/`saveBmp` to aliasy tych samych funkcji.

## Obraz różnicowy

`diff(a,b,relativeScale)` liczy dla każdego piksela `a` (baza):
`R=|Ra-Rb|`, `G=|Ga-Gb|`, `B=|Ba-Bb|`, `A=255`. Przy tym samym rozmiarze
i skali 1 porównanie jest 1:1. Przy różnych wymiarach (albo innej skali)
próbkuje `b` nearest-neighborem wokół środków obrazów, tak jak widać
po ustawieniu skali względnej. Poza `b` bierze (0,0,0).
Wynik ma rozmiar bazy (przy bazie L: `diff(lewy,prawy,...)`, przy P
odwrotnie); zapis `saveBmp`.

![Rysunek 4. Przykładowy obraz różnicowy dwóch zdjęć.](screens/04_diff.jpg)

## Wycinek i sklejenie

`cropStitch(a,b,x,y,w,h,relativeScale)` wycina prostokąt z `a` (baza), a z `b`
bierze odpowiadajace piksele po skali (jak w `diff`, nearest-neighbor od
srodkow). Potem skleja obok siebie (wynik `2*cw` na `ch`). Puste zaznaczenie
= pusty wynik.

![Rysunek 5. Sklejony wycinek ROI (lewy | prawy).](screens/05_stitch.jpg)
