// smoke jak App: load sample'ow -> viewport -> diff/crop/zapis
#include "image.h"
#include "view.h"

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

static int fail(const char* msg)
{
    std::cerr << "FAIL: " << msg << "\n";
    return 1;
}

int main(int argc, char** argv)
{
    const fs::path root = (argc > 1) ? argv[1] : ".";
    const fs::path samples = root / "assets" / "samples";
    const fs::path outDir = root / "assets" / "samples";

    // 1) BMP same size -> load + viewport + diff
    ImageBuffer left, right;
    if (!loadImage((samples / "para_same_a.bmp").string(), left))
        return fail("load para_same_a.bmp");
    if (!loadImage((samples / "para_same_b.bmp").string(), right))
        return fail("load para_same_b.bmp");

    sf::RenderWindow window(sf::VideoMode({800, 500}), "smoke");
    Viewport vp;
    if (!vp.setLeftImage(left) || !vp.setRightImage(right))
        return fail("viewport setLeft/Right");

    vp.setZoom(2.0);
    vp.setZoomMode(ZoomMode::Continuous);
    vp.setZoom(1.5);
    vp.zoomIn();
    vp.zoomOut();
    vp.setRelativeScale(true);

    const sf::FloatRect area({0.f, 40.f}, {800.f, 420.f});
    window.clear(sf::Color(40, 40, 40));
    vp.render(window, area);
    window.display();

    ImageBuffer d = diff(left, right);
    if (d.rgba.empty())
        return fail("diff pusty na para_same");
    const auto diffPath = (outDir / "_smoke_diff.bmp").string();
    if (!saveBmp(diffPath, d))
        return fail("save diff");

    // 2) ROI cropStitch
    // sztuczny ROI: srodek 32x32 na 64x64
    ImageBuffer stitch = cropStitch(left, right, 16, 16, 32, 32);
    if (stitch.width != 64 || stitch.height != 32 || stitch.rgba.empty())
        return fail("cropStitch zly rozmiar");
    if (!saveBmp((outDir / "_smoke_stitch.bmp").string(), stitch))
        return fail("save stitch");

    // 3) rozne rozmiary - diff ma byc pusty, viewport OK, status jak w App
    ImageBuffer da, db;
    if (!loadImage((samples / "para_diff_a.bmp").string(), da))
        return fail("load para_diff_a");
    if (!loadImage((samples / "para_diff_b.bmp").string(), db))
        return fail("load para_diff_b");
    if (!vp.setLeftImage(da) || !vp.setRightImage(db))
        return fail("viewport rozne rozmiary");
    ImageBuffer d2 = diff(da, db);
    if (!d2.rgba.empty())
        return fail("diff na roznych rozmiarach powinien byc pusty");
    // crop wspolny obszar
    ImageBuffer st2 = cropStitch(da, db, 0, 0, 40, 40);
    if (st2.rgba.empty())
        return fail("cropStitch na roznych rozmiarach");
    if (!saveBmp((outDir / "_smoke_stitch_diffsize.bmp").string(), st2))
        return fail("save stitch diffsize");

    // 4) png/jpg
    ImageBuffer png, jpg;
    if (!loadImage((samples / "para_same_a.png").string(), png))
        return fail("load png");
    if (!loadImage((samples / "para_same_b.jpg").string(), jpg))
        return fail("load jpg");
    if (png.width != left.width || jpg.width != right.width)
        return fail("png/jpg rozmiar != bmp");

    // 5) zly plik - jak App: nie pada
    ImageBuffer bad;
    if (loadImage((samples / "nie_ma.bmp").string(), bad))
        return fail("zly plik sie wczytal");

    window.close();
    std::cout << "ok smoke e2e (bmp/png/jpg, diff, crop, viewport, bledy)\n";
    return 0;
}
