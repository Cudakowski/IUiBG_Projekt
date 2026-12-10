## Moduł Viewport

Pliki: `SRC/include/view/view.h`, `SRC/src/view/view.cpp`.

Dostaje `ImageBuffer`, robi tekstury/sprite'y. `handleEvent` (zoom/pan/ROI),
`render` (lewy | kreska | prawy). `ViewState` trzyma zoom, offset, tryb i
`relativeScale`. `setRelativeScale` / `fitRelativeScale` pod suwak i
Dopasuj. `getRoiInImagePixels` / `clearRoi` pod zapis wycinka. Sam nic nie
wczytuje z dysku.
