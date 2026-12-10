# 8. Testowanie (scenariusz wspolny)

Testy jednostkowe obrazu (`test_bmp`) sa opisane osobno. Tu jest
scenariusz reczny end-to-end na calym programie - to, co kleimy przed
oddaniem na czystej maszynie.

Przygotowanie: zbudowany `ProjektIUiBG`, sample z `assets/samples/`
(`para_same_*.bmp`, `para_diff_*.bmp`, pary png/jpg, para o roznych
rozmiarach jesli jest).

1. Start programu - puste panele, status prosi o otwarcie obrazow.
2. Plik / Otworz lewy i prawy na `para_same_a.bmp` / `para_same_b.bmp`.
   Oba widac obok siebie, kreska na srodku.
3. Zoom skokowy (+ / - albo suwak) - obie strony rosną tak samo.
   Przesuniecie lewym przyciskiem rusza oba obrazy.
4. Plik / Zapisz roznice - wychodzi BMP; przy tej samej parze prawie
   czarny, przy `para_diff_*` widać jasniejsze roznice.
5. Widok / Zoom plynny - suwak nie skacze po progach.
6. Wczytac pare o roznych rozmiarach - na statusie "Rozne rozmiary...",
   skala wzgledna dopasowuje szerokosci. Zapisz roznice ma sie nie udac
   (pusty wynik), bo `diff` wymaga identycznego rozmiaru.
7. Prawy przycisk - zaznaczyc ROI, Plik / Zapisz wycinek - jeden BMP
   z dwoma wycinkami obok siebie.
8. Celowe bledy: zla sciezka / uszkodzony plik - status z komunikatem,
   program nie pada, poprzedni obraz zostaje.

Jak to przejdzie, uznajemy wersje podstawowa + rozszerzenia za dzialajace
pod katem oddania. Viewport sync i ImageCore maja jeszcze swoje testy
po stronie autorow modulow.
