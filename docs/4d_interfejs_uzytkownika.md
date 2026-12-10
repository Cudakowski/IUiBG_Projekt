# 4. Analiza projektu

## d) Specyfikacja interfejsu uzytkownika

Program ma jedno okno SFML. Na gorze jest menu ImGui, pod nim pasek
narzedzi ze suwakiem zoomu, na dole pasek statusu. Srodek zajmuje
viewport: dwa obrazy obok siebie, rozdzielone pionowa kreska.

Menu Plik:
- Otworz lewy... / Otworz prawy... - dialog wyboru pliku (BMP, PNG, JPG).
  Po udanym wczytaniu obraz ląduje w odpowiednim panelu, sciezka na statusie.
  Jak plik sie nie otworzy, stary obraz zostaje, na dole jest komunikat bledu.
- Zapisz roznice... - aktywne dopiero gdy sa oba obrazy. Liczy `diff` i
  zapisuje BMP. Przy roznych rozmiarach wynik jest pusty i nic nie
  zapisujemy, tylko komunikat.
- Zapisz wycinek (ROI)... - aktywne gdy sa oba obrazy i zaznaczony
  prostokat. Woła `cropStitch` i zapisuje sklejony wycinek do BMP.
- Wyjscie - zamyka program.

Menu Widok:
- Zoom skokowy / Zoom plynny - tryb powiekszenia (progi albo float).
- Skala wzgledna - wlacza/wylacza dopasowanie prawego obrazu do lewego
  przy roznych wymiarach.
- Reset widoku - zoom 100%, offset na zero, czysci ROI.
- Wyczysc ROI - tylko zaznaczenie.

Pasek pod menu: suwak "Zoom %", przyciski "-" / "+", napis z aktualnym
trybem. W trybie skokowym suwak skacze po progach 25-800%, w plynnym
chodzi plynniej (ok. 10-1600%).

Mysz w obszarze viewportu:
- lewy przycisk - wspolne przesuwanie obu obrazow,
- kolo - zoom (wspolny),
- prawy przycisk - rysowanie prostokata ROI na jednym panelu.

Pasek statusu pokazuje ostatnia akcje (wczytanie, zapis, blad). Jak oba
obrazy maja rozne wymiary, dokleja sie tez info o skali wzglednej.
