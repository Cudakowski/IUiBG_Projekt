## Zoom, pan, skala względna, ROI

Baza skali (`relativeBase`: L albo P na pasku) mówi, względem którego
obrazu liczymy `relativeScale`. Przy bazie L (domyslnie): Dopasuj =
`szer_L / szer_R`, zoom `zoomR = zoomL * relativeScale`. Przy bazie P:
Dopasuj = `szer_P / szer_L`, zoom `zoomL = zoomR * relativeScale`.
Suwak Zoom % steruje zoomem bazy. Tryb skokowy: progi
25/50/100/200/400/800%, płynny: float ok. 0.1-16. Pan to jeden `offset`
(LMB). Tekstury bez smooth, żeby przy zoomie widać było kwadratowe piksele.

ROI: RMB rysuje prostokąt, `getRoiInImagePixels()` przelicza go na piksele
obrazu bazowego (z zoomem/offsetem, mapa przez srodek jak skala). App przy
zapisie woła `cropStitch(..., relativeScale)`.
