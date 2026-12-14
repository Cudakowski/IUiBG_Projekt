## Moduł App

`main` woła `runApp()` (`SRC/src/app/app.cpp`). Okno 1280x720, ImGui, lokalnie
Viewport + dwa buffery + status + wartosci suwakow zoomu i skali wzglednej.

```
Plik --> loadImage --> setLeft/RightImage --> ekran
     --> diff(..., relativeScale) wg relativeBase --> saveBmp
     --> getRoi + cropStitch --> saveBmp
```

Pętla: eventy → menu/toolbar/dialogi → `clear` + `resetGLStates` →
`viewport.render` → status → `ImGui::SFML::Render` → display.
Na pasku: Zoom %, Skala wzgledna % (+ Dopasuj), baza L/P.
Bez `resetGLStates` ImGui psuje stan GL i tekstury wychodzą jak jeden piksel.
Obszar roboczy liczą `menuBarH`/`toolBarH`/`statusBarH`/`contentArea`.
