# 1. Tytuł projektu i autorzy

Projekt nr 17: Porównywanie obrazów.

Autorzy: Emilia, Wojciech Osowski, Krzysztof.

Emilia robi część od obrazów: wczytanie i zapis plików, obraz różnicowy, wycięcie fragmentu z obu zdjęć i sklejenie ich obok siebie. Kod siedzi w `SRC/include/image` i `SRC/src/image`.

Wojciech Osowski robi podgląd: dwa zdjęcia obok siebie, pionowa kreska, wspólne powiększenie i przesuwanie, później też zaznaczenie prostokąta. Kod w `SRC/include/view` i `SRC/src/view`.

Krzysztof składa to w program: okno, menu, dialogi plików, podpięcie wczytywania do podglądu, CMake i złożenie dokumentacji do oddania. Kod w `SRC/include/app` i `SRC/src/app`.

# 2. Opis projektu

Program ma ułatwić porównywanie dwóch zdjęć. Oba widać w jednym oknie, obok siebie, w tej samej skali, przedzielone pionową kreską. Jak zdjęcie nie mieści się w obszarze roboczym, da się je powiększać i przesuwać, tak samo po lewej i po prawej.

Oprócz podglądu program liczy obraz różnicowy. W każdym pikselu odejmuje składowe koloru jednego zdjęcia od drugiego i zostawia wartość bezwzględną. Wynik można zapisać do pliku BMP.

Wersja rozszerzona dokłada dowolne powiększenie (nie tylko skoki 50/100/200/400%), zdjęcia o różnych rozmiarach, zapis sklejonego wycinka oraz formaty inne niż BMP.

# 3. Założenia wstępne

W wersji podstawowej trzymamy się zlecenia. Program wczytuje dwa pliki BMP i pokazuje je w jednym oknie, rozdzielone pionową kreską. Powiększenie jest wspólne i skokowe: 50%, 100%, 200%, 400% i dalej tak samo, przez zmianę rozmiaru piksela. Przesuwanie widocznego kawałka też jest wspólne dla obu stron. Obraz różnicowy to |R1-R2|, |G1-G2|, |B1-B2|. Da się go zapisać jako BMP.

Do tego przyjmujemy kilka rzeczy, których zlecenie nie doprecyzowuje.

Piszemy w C++17. Okno i kontrolki robimy tak jak na laboratoriach: SFML 3 i ImGui (imgui-SFML). Nie rysujemy sceny sami przez OpenGL ani DirectX. Budowanie idzie przez CMake. Program ma działać na Linuxie.

Zdjęcie po wczytaniu trzymamy jako szerokość, wysokość i tablicę bajtów RGBA. Menu i podgląd nie parsują pliku same. Proszą o wczytanie albo zapis i dostają gotowy bufor.

W wersji podstawowej oba zdjęcia mają ten sam rozmiar w pikselach. Jak szerokość albo wysokość się nie zgadza, różnicy nie liczymy i nie zapisujemy pustego pliku. Różne rozmiary wchodzą dopiero w rozszerzeniu, i to dopiero po ustawieniu skali jednego zdjęcia względem drugiego.

Przy różnicy kanał alfa ustawiamy na 255. Liczą się tylko R, G i B.

Jak plik się nie otworzy (zła ścieżka, uszkodzony plik, format którego nie umiemy), program zostaje otwarty. Nie podmieniamy obrazu, który już był wczytany.

Jest jedno okno. Zamknięcie okna albo Plik / Wyjście kończy program.

Wersję rozszerzoną też robimy: dowolny stopień powiększenia, różne rozmiary ze skalą względną, zaznaczenie prostokąta i zapis sklejonych wycinków do BMP, oraz wczytywanie PNG i JPG.

Oddanie: działający program, źródła i dokumentacja PDF, spakowane jako `17.7z` (kompresja Ultra) z katalogami DOC, SRC i BIN. Mailem idzie tylko link do archiwum.
