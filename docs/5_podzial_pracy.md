# 5. Podzial pracy i analiza czasowa

Prace podzielilismy na trzy moduly (ImageCore, Viewport, App), zeby kazdy
mogl robic swoja czesc prawie bez kolizji w gicie. Wspolny kontrakt
(`ImageBuffer`, `ViewState`, kilka funkcji) ustalilismy na starcie.

Emilia - ImageCore: wczytywanie/zapis (BMP, pozniej PNG/JPG), obraz
roznicowy, `cropStitch`, testy na sample'ach, docs od obrazow (§4a-b,
czesc §4c, §6 I/O/diff/crop, §7-8 obrazu).

Wojciech Osowski - Viewport: split view z kreska, zoom skokowy i plynny,
wspolny pan, skala wzgledna, zaznaczanie ROI, docs od widoku (czesc §4c/d,
§6 zoom/pan, §7-8 UI).

Krzysztof - App i oddanie: okno ImGui/SFML, menu, dialogi, suwak zoomu,
status, podpiecie load/diff/ROI do API, CMake, README, skladanie PDF
i archiwum `17.7z`, docs §1-3, §4e-f, czesc §4d, §5, §9.

Harmonogram (skrocony):
- tydzien 0 - kontrakt API, repo, puste okno, szkice docs
- sprint 1 - load/save, split+zoom, menu i podpiecie load
- sprint 2 - diff + synchroniczny zoom/pan, zapis roznicy, logi bledow
- sprint 3 - PNG/JPG, crop/stitch, dowolny zoom, ROI, suwak, status
  roznych rozmiarow
- sprint 4 - dokonczenie docs, testy, BIN/DOC/SRC, `17.7z`, soft deadline
  20.12 (twardy 01.01)

Spotkania statusowe co niedziele (~30-45 min). PR-y reviewuje osoba
z innego modulu. Cudzych katalogow nie ruszamy bez zgody.
