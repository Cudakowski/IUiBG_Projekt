# 8. Testowanie

## Moduł obrazu (`test_bmp`)

Sample w `assets/samples/`: `para_same_*` (64x64), `para_diff_*` (różne rozmiary),
plus png/jpg. Testy: round-trip BMP, `diff` w pamięci i na sample, `cropStitch`
(przycinanie, różne rozmiary), formaty, złe ścieżki. Exit 0 = OK.

Niezmienniki: po load `rgba.size()==w*h*4`; `diff` ma A=255; niepusty stitch
ma `width==2*cw`.
