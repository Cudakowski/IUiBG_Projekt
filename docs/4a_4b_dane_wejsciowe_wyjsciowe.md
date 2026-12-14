# 4. Analiza projektu

## a) Specyfikacja danych wejściowych

Na wejściu dwa pliki rastrowe (lewy i prawy), wybrane z dysku. Podstawowo BMP,
w rozszerzeniu też PNG i JPG. Oczekujemy poprawnego odczytu R, G, B (0-255).
Alfę zapamiętujemy przy load, ale przy `diff` i tak ustawiamy A=255.
W wersji podstawowej oba obrazy mają ten sam rozmiar w pikselach. Uszkodzony
albo nieznany plik = niepowodzenie wczytania.

## b) Opis oczekiwanych danych wyjściowych

Wyjście do pliku: BMP z obrazem różnicowym `|R|,|G|,|B|` (rozmiar bazy
L albo P; przy różnych wejściach po skali względnej) albo BMP ze sklejonym
wycinkiem ROI. Sam podgląd na ekranie (zoom, pan) nie jest „danymi
wyjściowymi w pliku”.
