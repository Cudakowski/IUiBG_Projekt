## c) Zdefiniowanie struktur danych

`ImageBuffer`: `width`, `height`, `rgba` (kolejne bajty R,G,B,A wierszami;
długość `width*height*4`). Taką postać mają load, `diff` i `cropStitch`.

`ViewState` (viewport): `zoomL`/`zoomR`, wspólny `offset`, tryb zoomu
(Discrete/Continuous), `relativeScale` (float - wzgledne powiekszenie
prawego wzgledem lewego). ROI trzymamy osobno i dopiero
`getRoiInImagePixels()` daje prostokąt pod `cropStitch`.
