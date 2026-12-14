# 1. Tytuł projektu i autorzy

Projekt nr 17: Porównywanie obrazów.

Autorzy: Emilia, Wojciech Osowski, Krzysztof.

Emilia - ImageCore (`SRC/.../image`): wczytanie/zapis, obraz różnicowy, crop+stitch.
Wojciech Osowski - Viewport (`SRC/.../view`): split, zoom/pan, skala względna, ROI.
Krzysztof - App (`SRC/.../app`): okno, menu, dialogi, CMake, PDF, `17.7z`.

# 2. Opis projektu

Program pokazuje dwa zdjęcia obok siebie, w tej samej skali, z pionową kreską.
Zoom i przesuwanie są wspólne. Da się policzyć obraz różnicowy `|RGB|` i zapisać
go do BMP. W rozszerzeniu: dowolny zoom, różne rozmiary, wycinek ROI i PNG/JPG.

# 3. Założenia wstępne

Trzymamy się zlecenia: C++17, SFML 3 + ImGui (jak na labach), bez własnego OpenGL/
DirectX, CMake, Linux. Obraz w pamięci to szerokość, wysokość i RGBA.
Przy tym samym rozmiarze `diff` idzie 1:1; przy różnym bierze `relativeScale`
z widoku (wynik w rozmiarze bazy L albo P).
Alfa w różnicy = 255. Błąd wczytania nie zamyka programu i nie kasuje starego
obrazu. Oddanie: `17.7z` (Ultra) z DOC/SRC/BIN, mailem tylko link.
