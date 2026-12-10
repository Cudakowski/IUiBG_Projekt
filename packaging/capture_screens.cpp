// jednorazowo: dwa sample obok siebie do PNG (docs/screens)
#include <SFML/Graphics.hpp>

#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

static bool saveWindow(sf::RenderWindow& window, const fs::path& path)
{
    sf::Texture tex(window.getSize());
    tex.update(window);
    return tex.copyToImage().saveToFile(path.string());
}

static void drawPair(sf::RenderWindow& window, const sf::Texture& tL,
                     const sf::Texture& tR, float zoom)
{
    window.clear(sf::Color(40, 40, 40));
    const auto size = window.getSize();
    const float mid = size.x * 0.5f;

    sf::Sprite sL(tL);
    sf::Sprite sR(tR);
    sL.setScale({zoom, zoom});
    sR.setScale({zoom, zoom});
    sL.setPosition({20.f, 40.f});
    sR.setPosition({mid + 20.f, 40.f});
    window.draw(sL);
    window.draw(sR);

    sf::RectangleShape line({2.f, static_cast<float>(size.y)});
    line.setPosition({mid - 1.f, 0.f});
    line.setFillColor(sf::Color(200, 200, 200));
    window.draw(line);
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

    sf::Texture tA, tB, tDa, tDb;
    if (!tA.loadFromFile(samples / "para_same_a.bmp") ||
        !tB.loadFromFile(samples / "para_same_b.bmp")) {
        std::cerr << "brak para_same_*.bmp\n";
        return 1;
    }

    drawPair(window, tA, tB, 4.f);
    drawPair(window, tA, tB, 4.f);
    if (!saveWindow(window, outDir / "01_split_view.png"))
        return 1;

    drawPair(window, tA, tB, 8.f);
    drawPair(window, tA, tB, 8.f);
    if (!saveWindow(window, outDir / "02_zoom.png"))
        return 1;

    if (tDa.loadFromFile(samples / "para_diff_a.bmp") &&
        tDb.loadFromFile(samples / "para_diff_b.bmp")) {
        drawPair(window, tDa, tDb, 3.f);
        drawPair(window, tDa, tDb, 3.f);
        if (!saveWindow(window, outDir / "03_rozne_rozmiary.png"))
            return 1;
    }

    window.close();
    std::cout << "ok " << outDir << "\n";
    return 0;
}
