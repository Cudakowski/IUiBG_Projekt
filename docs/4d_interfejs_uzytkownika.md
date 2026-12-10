## d) Specyfikacja interfejsu użytkownika

Jedno okno SFML: menu ImGui, pasek ze suwakami zoomu i skali względnej,
na dole status, w środku dwa panele z pionową kreską.

Plik: Otwórz lewy/prawy, Zapisz różnicę, Zapisz wycinek (ROI), Wyjście.
Widok: zoom skokowy/płynny, dopasuj skale względną, reset, wyczyść ROI.
Pasek: suwak Zoom %, +/- , suwak Skala względna %, przycisk Dopasuj.
Mysz: LMB = pan, kółko = zoom, RMB = zaznaczenie ROI.

Przy różnych rozmiarach najpierw ustawia się skalę względną (suwak albo
Dopasuj = stosunek szerokości), a potem zoom idzie synchronicznie.

![Rysunek 1. Dwa zdjęcia obok siebie (zoom 100%).](screens/01_split_view.jpg)

![Rysunek 2. Ten sam widok po powiększeniu.](screens/02_zoom.jpg)

![Rysunek 3. Różne rozmiary ze skalą względną.](screens/03_rozne_rozmiary.jpg)
