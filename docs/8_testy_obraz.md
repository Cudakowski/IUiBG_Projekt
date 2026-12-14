# 8. Testowanie

## Moduł obrazu (`test_bmp`)

Sample w `assets/samples/`: `para_same_*` (320x240, dwa zdjęcia), `para_diff_*`
(320x240 i 400x300), plus png/jpg. Testy: round-trip BMP, `diff` 1:1 i ze
skalą na różnych rozmiarach (tez odwrotnie, jak baza P), `cropStitch`,
formaty, złe ścieżki. Exit 0 = OK.

Niezmienniki: po load `rgba.size()==w*h*4`; `diff` ma A=255; niepusty stitch
ma `width==2*cw`.
