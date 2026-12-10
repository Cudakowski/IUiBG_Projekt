# 4. Analiza projektu

## f) Wybór narzędzi

Program piszemy w C++17. Okno i rysowanie bierzemy z SFML 3 (Graphics,
Window, System) - tak jak na laboratoriach. Interfejs (menu, paski, dialogi)
robimy w Dear ImGui, podpiętym przez imgui-SFML. Dzięki temu nie trzeba
samemu kleić kontrolek pod OpenGL ani DirectX; zlecenie i tak tego zabrania.

Do wyboru pliku na dysku używamy ImGuiFileDialog (też był na labach).
Wczytywanie i zapis bitmap idzie przez `sf::Image` z SFML - rozpoznaje BMP,
a przy okazji PNG i JPG, więc nie piszemy własnego parsera formatów od zera.

Budowanie projektu jest na CMake. Źródła siedzą w `SRC/`, zewnętrzne nagłówki
imgui leżą obok. Program ma iść na Linuxie; SFML linkujemy statycznie tak jak
w przykładach z zajęć.

Dokumentację robimy w Markdown w `docs/`, a na koniec złożymy z tego PDF
(Overleaf / LaTeX albo eksport z edytora). Archiwum oddaniowe `17.7z` pakujemy
skryptem z katalogu `packaging/`.
