## Zoom, pan, skala względna, ROI

Wspólny `zoomL`; `zoomR = zoomL * relativeFactorR` (jak włączona skala
względna: `szer_L / szer_R`). Tryb skokowy: progi 25/50/100/200/400/800%,
płynny: float ok. 0.1-16. Pan to jeden `offset` (LMB). Tekstury bez smooth,
żeby przy zoomie widać było kwadratowe piksele.

ROI: RMB rysuje prostokąt, `getRoiInImagePixels()` przelicza go na piksele
lewego obrazu (z zoomem/offsetem). App przy zapisie woła `cropStitch`.
