# 7. Kodowanie

## Moduł obrazu

Pliki: `SRC/include/image/image.h`, `SRC/src/image/image.cpp`.

```
plik --> loadImage --> ImageBuffer
ImageBuffer a,b --> diff / cropStitch --> ImageBuffer --> saveBmp
```

Publiczne: `loadImage`/`saveImage`, `loadBmp`/`saveBmp`, `diff`, `cropStitch`.
W środku `validBuffer` (rozmiar + długość `rgba`). Bez okna, tylko SFML Graphics.
