## Zoom, pan, skala względna, ROI

Najpierw ustalamy względne powiększenie prawego względem lewego
(`relativeScale`, suwak albo `fitRelativeScale` = `szer_L / szer_R`).
Potem wspólny zoom: `zoomR = zoomL * relativeScale`. Tryb skokowy: progi
25/50/100/200/400/800%, płynny: float ok. 0.1-16. Pan to jeden `offset`
(LMB). Tekstury bez smooth, żeby przy zoomie widać było kwadratowe piksele.

ROI: RMB rysuje prostokąt, `getRoiInImagePixels()` przelicza go na piksele
lewego obrazu (z zoomem/offsetem). App przy zapisie woła `cropStitch`.
