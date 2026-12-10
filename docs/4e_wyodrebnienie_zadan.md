## e) Wyodrębnienie i zdefiniowanie zadań

ImageCore - wczytanie/zapis, `ImageBuffer`, `diff`, `cropStitch` (bez GUI).
Viewport - split, zoom/pan, skala względna, ROI w pikselach.
App - okno, menu, dialogi, status; woła tylko API obu modułów.
Dzięki temu image da się testować bez okna (`test_bmp`).
