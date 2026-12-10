#include "image.h"
#include "view.h"

#include <SFML/Graphics.hpp>

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

static bool saveWindow(sf::RenderWindow& window, const fs::path& path)
{
    sf::Texture tex(window.getSize());
    tex.update(window);
    return tex.copyToImage().saveToFile(path.string());
}

static void frame(sf::RenderWindow& window, Viewport& vp, const sf::FloatRect& area)
{
    window.clear(sf::Color(40, 40, 40));
    window.resetGLStates();
    vp.render(window, area);
    window.display();
}

int main(int argc, char** argv)
{
    const fs::path root = (argc > 1) ? argv[1] : ".";
    const fs::path samples = root / "assets" / "samples";
    const fs::path outDir = root / "docs" / "screens";
    fs::create_directories(outDir);

    sf::RenderWindow window(sf::VideoMode({1280, 720}), "shot");
    window.setFramerateLimit(30);
    const sf::FloatRect area({0.f, 0.f}, {1280.f, 720.f});

    ImageBuffer sameA, sameB, diffA, diffB;
    if (!loadImage((samples / "para_same_a.bmp").string(), sameA) ||
        !loadImage((samples / "para_same_b.bmp").string(), sameB)) {
        std::cerr << "brak para_same_*.bmp\n";
        return 1;
    }

    Viewport vp;
    if (!vp.setLeftImage(sameA) || !vp.setRightImage(sameB))
        return 1;

    vp.setZoomMode(ZoomMode::Discrete);
    vp.setZoom(1.0);
    frame(window, vp, area);
    frame(window, vp, area);
    if (!saveWindow(window, outDir / "01_split_view.jpg"))
        return 1;

    vp.setZoom(4.0);
    frame(window, vp, area);
    frame(window, vp, area);
    if (!saveWindow(window, outDir / "02_zoom.jpg"))
        return 1;

    if (!loadImage((samples / "para_diff_a.bmp").string(), diffA) ||
        !loadImage((samples / "para_diff_b.bmp").string(), diffB)) {
        std::cerr << "brak para_diff_*.bmp\n";
        return 1;
    }

    if (!vp.setLeftImage(diffA) || !vp.setRightImage(diffB))
        return 1;
    vp.setRelativeScale(true);
    vp.setZoom(2.0);
    frame(window, vp, area);
    frame(window, vp, area);
    if (!saveWindow(window, outDir / "03_rozne_rozmiary.jpg"))
        return 1;

    ImageBuffer d = diff(sameA, sameB);
    if (d.rgba.empty() || !saveImage((outDir / "04_diff.jpg").string(), d)) {
        std::cerr << "diff screen fail\n";
        return 1;
    }

    ImageBuffer st = cropStitch(sameA, sameB, 80, 60, 100, 80);
    if (st.rgba.empty() || !saveImage((outDir / "05_stitch.jpg").string(), st)) {
        std::cerr << "stitch screen fail\n";
        return 1;
    }

    window.close();
    std::cout << "ok " << outDir << "\n";
    return 0;
}
