## Moduł App

`main` woła `runApp()` (`SRC/src/app/app.cpp`). Okno 1280x720, ImGui, lokalnie
Viewport + dwa buffery + status.

```
Plik --> loadImage --> setLeft/RightImage --> ekran
     --> diff --> saveBmp
     --> getRoi + cropStitch --> saveBmp
```

Pętla: eventy → menu/toolbar/dialogi → `viewport.render` → status → display.
Obszar roboczy liczą `menuBarH`/`toolBarH`/`statusBarH`/`contentArea`.
