# 9. Wdrozenie, raport i wnioski

Program budujemy CMake'em (katalog `build/` w rootcie albo stary sposob
w `SRC/build`). Binarke Release wrzucamy do `BIN/`. Zrodla sa w `SRC/`,
PDF dokumentacji w `DOC/`. Archiwum oddaniowe sklada skrypt
`packaging/pack.sh` - robi `17.7z` (Ultra) z katalogami DOC, SRC, BIN.
Przy binarke leza tez sample w `BIN/samples/`, zeby dalo sie od razu
cos otworzyc po wypakowaniu.

Na czystej maszynie grupy wystarczy wypakowac archiwum i odpalic
`BIN/ProjektIUiBG` (zaleznosci SFML/OpenGL jak na labach).

Co sie udalo: wersja podstawowa end-to-end (dwa BMP, kreska, sync zoom/pan,
roznica, zapis), plus rozszerzenia (png/jpg, dowolny zoom, skala wzgledna,
ROI + sklejony wycinek). Moduly dalo sie robic osobno dzieki prostemu
kontraktowi `ImageBuffer` / `ViewState`.

Co poszlo gorzej: dokumentacja powstawala kawalkami w Markdown i dopiero
na koncu sklejalismy PDF - przy nastepnym projekcie lepiej od razu trzymac
jeden szablon Overleafa. Binarka jest pod Linux; Windows osobno nie
skladalismy.

Mail z oddaniem: tylko link do `17.7z` (Drive / release), bez zalacznika.
