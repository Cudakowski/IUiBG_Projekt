# 6. Opracowanie i opis niezbędnych algorytmów

## Wczytywanie / zapis

`loadImage` woła `sf::Image::loadFromFile`, kopiuje rozmiar i RGBA do
`ImageBuffer`. `saveImage` robi odwrotnie; format bierze z rozszerzenia
(`.bmp` / `.png` / `.jpg`). Pusta ścieżka albo zły plik = `false`.
`loadBmp`/`saveBmp` to aliasy tych samych funkcji.

## Obraz różnicowy

`diff(a,b)` wymaga tego samego rozmiaru. Dla każdego piksela:
`R=|Ra-Rb|`, `G=|Ga-Gb|`, `B=|Ba-Bb|`, `A=255`. Przy różnych wymiarach
zwraca pusty buffer. Wynik zapisujemy `saveBmp`.

![Rysunek 4. Przykładowy obraz różnicowy dwóch zdjęć.](screens/04_diff.jpg)

## Wycinek i sklejenie

`cropStitch(a,b,x,y,w,h)` przycina prostokąt do części wspólnej obu obrazów,
potem kopiuje wycinki obok siebie (wynik `2*cw` na `ch`). Puste zaznaczenie
= pusty wynik.

![Rysunek 5. Sklejony wycinek ROI (lewy | prawy).](screens/05_stitch.jpg)
