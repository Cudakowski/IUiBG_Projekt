# 6. Algorytmy - zoom, skala wzgledna, ROI (ciag dalszy)

Obraz roznicowy, wczytywanie/zapis i sam `cropStitch` sa opisane w osobnym
fragmencie (ImageCore). Tu jest to, co robi viewport i jak App to skleja:
powiekszenie, dopasowanie roznych rozmiarow i zapis zaznaczonego wycinka.

## Zoom

Stan widoku trzyma jeden wspolny zoom dla obu paneli (`zoomL`). Po prawej
mnozymy go jeszcze przez wspolczynnik skali wzglednej, wiec `zoomR` moze
wyjsc inny niz lewy, ale przesuwanie i "poziom powiekszenia" i tak sa
wspolne.

Sa dwa tryby:

- skokowy - zoom skacze po progach 25%, 50%, 100%, 200%, 400%, 800%
  (w kodzie to 0.25, 0.5, 1, 2, 4, 8). Suwak albo kolo myszy przyciaga
  wartosc do najblizszego progu.
- plynny - zoom to zwykle `double` w zakresie mniej wiecej 0.1-16.
  Suwak ustawia go bezposrednio, kolo myszy mnozy / dzieli przez 1.15.

App pokazuje suwak "Zoom %" na pasku pod menu. Zmiana suwaka woła
`Viewport::setZoom`. Plus/minus na pasku to `zoomIn` / `zoomOut`.
W menu Widok da sie przelaczyc tryb skokowy/plynny i zresetowac widok.

Przesuwanie (pan) jest wspolne: ten sam `offset` dla lewej i prawej strony.
Lewy przycisk myszy ciagnie obraz, kolo zmienia zoom. Offset jest
przycinany, zeby nie odjezdzac w nieskonczonosc poza panel.

## Skala wzgledna (rozne rozmiary)

Jak lewy i prawy obraz maja inna szerokosc/wysokosc, samo pokazanie ich
1:1 nic nie daje przy porownywaniu. Przy wlaczonej skali wzglednej
viewport liczy:

`relativeFactorR = szerokosc_lewego / szerokosc_prawego`

i ustawia `zoomR = zoomL * relativeFactorR`. Szerokosci "na ekranie"
mniej wiecej sie pokrywaja, nawet jak pliki maja inne wymiary w pikselach.

App na pasku statusu dokleja info, jak oba obrazy maja rozne wymiary
(np. "Rozne rozmiary: lewy AxB, prawy CxD (skala wzgledna)."). Trzyma sie
to obok zwyklych komunikatow (wczytanie, zapis), nie znika po kolejnej
akcji. Same liczenie roznicy pikseli (`diff`) nadal wymaga identycznego
rozmiaru - przy roznych wymiarach zapis roznicy sie nie uda. Do porownania
fragmentow przy roznych rozmiarach jest wycinek ROI.

Skale wzgledna da sie wylaczyc z menu Widok.

## Zaznaczenie ROI i zapis wycinka

Prawy przycisk myszy na jednym panelu rysuje prostokat. Viewport trzyma
go we wspolrzednych ekranu, a `getRoiInImagePixels()` przelicza go na
piksele obrazu bazowego (wspolrzedne liczone wzgledem lewego bufora,
z uwzglednieniem zoomu, offsetu i skali wzglednej). Jak zaznaczenie jest
za male albo wychodzi poza obraz, funkcja zwraca pusto.

App w menu Plik ma "Zapisz wycinek (ROI)...". Pozycja jest aktywna dopiero
jak sa oba obrazy i jest poprawne ROI. Po wyborze sciezki App bierze
prostokat z viewportu i woła:

`cropStitch(lewy, prawy, x, y, w, h)`

Wynik to jeden BMP: lewy wycinek obok prawego. Jak `cropStitch` zwroci
pusty buffer (ROI poza wspolnym obszarem), nic nie zapisujemy i na statusie
jest blad. Po udanym zapisie sciezka ląduje na pasku statusu.

Czyszczenie zaznaczenia: Widok / Wyczysc ROI albo reset widoku.
