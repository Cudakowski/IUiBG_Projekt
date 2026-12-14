## d) Specyfikacja interfejsu użytkownika

Jedno okno SFML: menu ImGui, pasek ze suwakami zoomu i skali względnej,
na dole status, w środku dwa panele z pionową kreską.

Plik: Otwórz lewy/prawy, Zapisz różnicę, Zapisz wycinek (ROI), Wyjście.
Widok: zoom skokowy/płynny, dopasuj skale względną, reset, wyczyść ROI.
Pasek: suwak Zoom %, +/- , suwak Skala względna %, Dopasuj, baza L/P.
Mysz: LMB = pan, kółko = zoom, RMB = zaznaczenie ROI.

Przy różnych rozmiarach wybiera się baze (L albo P), ustawia skale
wzgledna (suwak albo Dopasuj = stosunek szerokosci wzgledem bazy),
a potem zoom idzie synchronicznie.

![Rysunek 1. Dwa zdjęcia obok siebie (zoom 100%).](screens/01_split_view.jpg)

![Rysunek 2. Ten sam widok po powiększeniu.](screens/02_zoom.jpg)

![Rysunek 3. Różne rozmiary ze skalą względną.](screens/03_rozne_rozmiary.jpg)
