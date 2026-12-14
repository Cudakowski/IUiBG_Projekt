#include "image.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <filesystem>

#ifndef SAMPLES_DIR
#define SAMPLES_DIR "../assets/samples"
#endif

static std::string tmpPath(const char* name)
{
    return (std::filesystem::temp_directory_path() / (std::string("iubg_test_") + name)).string();
}

static bool samePixels(const ImageBuffer& a, const ImageBuffer& b)
{
    if (a.width != b.width || a.height != b.height)
        return false;
    if (a.rgba.size() != b.rgba.size())
        return false;
    return a.rgba == b.rgba;
}

static bool roundTrip(const std::string& path)
{
    ImageBuffer img;
    if (!loadBmp(path, img)) {
        std::cerr << "load fail: " << path << "\n";
        return false;
    }

    if (img.width <= 0 || img.height <= 0) {
        std::cerr << "zly rozmiar po load: " << path << "\n";
        return false;
    }

    const std::size_t expect = static_cast<std::size_t>(img.width) * static_cast<std::size_t>(img.height) * 4;
    if (img.rgba.size() != expect) {
        std::cerr << "zly rozmiar rgba: " << path << "\n";
        return false;
    }

    const std::string outPath = tmpPath("roundtrip.bmp");
    if (!saveBmp(outPath, img)) {
        std::cerr << "save fail: " << outPath << "\n";
        return false;
    }

    ImageBuffer again;
    if (!loadBmp(outPath, again)) {
        std::cerr << "reload fail: " << outPath << "\n";
        return false;
    }

    if (!samePixels(img, again)) {
        std::cerr << "piksele sie nie zgadzaja po round-trip: " << path << "\n";
        return false;
    }

    std::cout << "ok " << path << " (" << img.width << "x" << img.height << ")\n";
    return true;
}

static bool testDiffMemory()
{
    ImageBuffer a;
    a.width = 2;
    a.height = 1;
    a.rgba = {
        10, 20, 30, 255,
        40, 50, 60, 255,
    };

    ImageBuffer b = a;
    b.rgba[0] = 15;
    b.rgba[5] = 45;

    ImageBuffer d = diff(a, b);
    if (d.width != 2 || d.height != 1 || d.rgba.size() != 8) {
        std::cerr << "diff: zly rozmiar wyniku\n";
        return false;
    }
    if (d.rgba[0] != 5 || d.rgba[1] != 0 || d.rgba[2] != 0 || d.rgba[3] != 255) {
        std::cerr << "diff: zly pierwszy piksel\n";
        return false;
    }
    if (d.rgba[4] != 0 || d.rgba[5] != 5 || d.rgba[6] != 0 || d.rgba[7] != 255) {
        std::cerr << "diff: zly drugi piksel\n";
        return false;
    }

    ImageBuffer zero = diff(a, a);
    for (std::size_t i = 0; i < zero.rgba.size(); i += 4) {
        if (zero.rgba[i] != 0 || zero.rgba[i + 1] != 0 || zero.rgba[i + 2] != 0 || zero.rgba[i + 3] != 255) {
            std::cerr << "diff(a,a): powinno byc czarne z A=255\n";
            return false;
        }
    }

    std::cout << "ok diff na bufferach w pamieci\n";
    return true;
}

static bool testDiffSamples(const std::string& dir)
{
    ImageBuffer left, right;
    if (!loadBmp(dir + "/para_same_a.bmp", left) || !loadBmp(dir + "/para_same_b.bmp", right)) {
        std::cerr << "diff samples: nie wczytalo pary\n";
        return false;
    }

    ImageBuffer d = diff(left, right);
    if (d.width != left.width || d.height != left.height) {
        std::cerr << "diff samples: zly rozmiar\n";
        return false;
    }

    const std::string outPath = tmpPath("diff.bmp");
    if (!saveBmp(outPath, d)) {
        std::cerr << "diff samples: nie zapisalo wyniku\n";
        return false;
    }

    ImageBuffer again;
    if (!loadBmp(outPath, again) || again.width != d.width || again.height != d.height) {
        std::cerr << "diff samples: reload wyniku fail\n";
        return false;
    }


    ImageBuffer small, big;
    if (!loadBmp(dir + "/para_diff_a.bmp", small) || !loadBmp(dir + "/para_diff_b.bmp", big)) {
        std::cerr << "diff samples: nie wczytalo pary roznej\n";
        return false;
    }
    const float scale = static_cast<float>(small.width) / static_cast<float>(big.width);
    ImageBuffer scaled = diff(small, big, scale);
    if (scaled.width != small.width || scaled.height != small.height || scaled.rgba.empty()) {
        std::cerr << "diff roznych rozmiarow ze skala: zly wynik\n";
        return false;
    }
    if (scaled.rgba[3] != 255) {
        std::cerr << "diff roznych rozmiarow: A powinno byc 255\n";
        return false;
    }

    const int er = std::abs(static_cast<int>(small.rgba[0]) - static_cast<int>(big.rgba[0]));
    const int eg = std::abs(static_cast<int>(small.rgba[1]) - static_cast<int>(big.rgba[1]));
    const int eb = std::abs(static_cast<int>(small.rgba[2]) - static_cast<int>(big.rgba[2]));
    if (scaled.rgba[0] != er || scaled.rgba[1] != eg || scaled.rgba[2] != eb) {
        std::cerr << "diff skala: zly piksel w rogu (0,0)\n";
        return false;
    }

    const std::string scaledPath = tmpPath("diff_scaled.bmp");
    if (!saveBmp(scaledPath, scaled)) {
        std::cerr << "diff skala: nie zapisalo BMP\n";
        return false;
    }
    ImageBuffer scaledReload;
    if (!loadBmp(scaledPath, scaledReload)
        || scaledReload.width != scaled.width || scaledReload.height != scaled.height) {
        std::cerr << "diff skala: reload fail\n";
        return false;
    }

    if (diff(small, big, 0.f).width != 0) {
        std::cerr << "diff skala 0 powinien byc pusty\n";
        return false;
    }

    const float scaleR = static_cast<float>(big.width) / static_cast<float>(small.width);
    ImageBuffer scaledR = diff(big, small, scaleR);
    if (scaledR.width != big.width || scaledR.height != big.height || scaledR.rgba.empty()) {
        std::cerr << "diff baza prawa: zly rozmiar\n";
        return false;
    }
    const int erR = std::abs(static_cast<int>(big.rgba[0]) - static_cast<int>(small.rgba[0]));
    const int egR = std::abs(static_cast<int>(big.rgba[1]) - static_cast<int>(small.rgba[1]));
    const int ebR = std::abs(static_cast<int>(big.rgba[2]) - static_cast<int>(small.rgba[2]));
    if (scaledR.rgba[0] != erR || scaledR.rgba[1] != egR || scaledR.rgba[2] != ebR) {
        std::cerr << "diff baza prawa: zly piksel w rogu (0,0)\n";
        return false;
    }

    std::cout << "ok diff na sample + zapis BMP\n";
    return true;
}

static bool testEdgeCases(const std::string& dir)
{
    ImageBuffer junk;

    if (loadBmp("", junk)) {
        std::cerr << "pusta sciezka nie powinna sie wczytac\n";
        return false;
    }

    if (saveBmp("", junk)) {
        std::cerr << "zapis na pusta sciezke nie powinien przejsc\n";
        return false;
    }

    if (loadBmp(dir + "/nie_ma_takiego.bmp", junk)) {
        std::cerr << "load nieistniejacego nie powinien przejsc\n";
        return false;
    }


    const std::string viaDots = dir + "/../samples/para_same_a.bmp";
    ImageBuffer via;
    if (!loadBmp(viaDots, via) || via.width <= 0) {
        std::cerr << "load przez sciezke z .. fail: " << viaDots << "\n";
        return false;
    }

    ImageBuffer empty;
    if (saveBmp(tmpPath("empty.bmp"), empty)) {
        std::cerr << "save pustego buffera nie powinien przejsc\n";
        return false;
    }

    ImageBuffer shortBuf;
    shortBuf.width = 2;
    shortBuf.height = 2;
    shortBuf.rgba = {1, 2, 3, 4};
    if (saveBmp(tmpPath("short.bmp"), shortBuf)) {
        std::cerr << "save za krotkiego rgba nie powinien przejsc\n";
        return false;
    }

    std::cout << "ok edge cases sciezek/bledow\n";
    return true;
}

static ImageBuffer makeGrid(int w, int h, unsigned char blue)
{
    ImageBuffer img;
    img.width = w;
    img.height = h;
    img.rgba.resize(static_cast<std::size_t>(w) * h * 4);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const std::size_t i = (static_cast<std::size_t>(y) * w + x) * 4;
            img.rgba[i] = static_cast<unsigned char>(x);
            img.rgba[i + 1] = static_cast<unsigned char>(y);
            img.rgba[i + 2] = blue;
            img.rgba[i + 3] = 255;
        }
    }
    return img;
}

static ImageBuffer makeSolid(int w, int h, unsigned char r, unsigned char g, unsigned char b)
{
    ImageBuffer img;
    img.width = w;
    img.height = h;
    img.rgba.resize(static_cast<std::size_t>(w) * h * 4, 255);
    for (std::size_t i = 0; i < img.rgba.size(); i += 4) {
        img.rgba[i] = r;
        img.rgba[i + 1] = g;
        img.rgba[i + 2] = b;
    }
    return img;
}

static bool pixelIs(const ImageBuffer& img, int x, int y, int r, int g, int b)
{
    const std::size_t i = (static_cast<std::size_t>(y) * img.width + x) * 4;
    return img.rgba[i] == r && img.rgba[i + 1] == g && img.rgba[i + 2] == b;
}

static bool testCropStitchMemory()
{
    ImageBuffer a = makeGrid(10, 8, 0);
    ImageBuffer b = makeGrid(10, 8, 200);

    ImageBuffer s = cropStitch(a, b, 2, 3, 4, 2);
    if (s.width != 8 || s.height != 2 || s.rgba.size() != 8 * 2 * 4) {
        std::cerr << "cropStitch: zly rozmiar " << s.width << "x" << s.height << "\n";
        return false;
    }

    if (!pixelIs(s, 0, 0, 2, 3, 0) || !pixelIs(s, 3, 1, 5, 4, 0)) {
        std::cerr << "cropStitch: zla lewa czesc\n";
        return false;
    }
    if (!pixelIs(s, 4, 0, 2, 3, 200) || !pixelIs(s, 7, 1, 5, 4, 200)) {
        std::cerr << "cropStitch: zla prawa czesc\n";
        return false;
    }


    ImageBuffer cut = cropStitch(a, b, 8, 6, 5, 5);
    if (cut.width != 4 || cut.height != 2) {
        std::cerr << "cropStitch: przyciecie nie dziala " << cut.width << "x" << cut.height << "\n";
        return false;
    }


    ImageBuffer neg = cropStitch(a, b, -3, -1, 5, 3);
    if (neg.width != 4 || neg.height != 2 || !pixelIs(neg, 0, 0, 0, 0, 0)) {
        std::cerr << "cropStitch: ujemne wspolrzedne zle\n";
        return false;
    }


    ImageBuffer small = makeGrid(5, 5, 0);
    ImageBuffer mixed = cropStitch(small, b, 0, 0, 10, 10);
    if (mixed.width != 10 || mixed.height != 5) {
        std::cerr << "cropStitch: rozne rozmiary zle " << mixed.width << "x" << mixed.height << "\n";
        return false;
    }

    ImageBuffer tiny = makeSolid(4, 4, 10, 20, 30);
    ImageBuffer big = makeSolid(8, 8, 200, 100, 50);
    big.rgba[0] = 1;
    big.rgba[1] = 2;
    big.rgba[2] = 3;
    ImageBuffer scaled = cropStitch(tiny, big, 0, 0, 4, 4, 0.5f);
    if (scaled.width != 8 || scaled.height != 4) {
        std::cerr << "cropStitch skala: zly rozmiar\n";
        return false;
    }
    if (!pixelIs(scaled, 0, 0, 10, 20, 30) || !pixelIs(scaled, 4, 0, 1, 2, 3)) {
        std::cerr << "cropStitch skala: zly rog (0,0)\n";
        return false;
    }

    if (cropStitch(a, b, 50, 50, 5, 5).width != 0 || cropStitch(a, b, 0, 0, 0, 5).width != 0) {
        std::cerr << "cropStitch: powinno byc pusto\n";
        return false;
    }
    ImageBuffer empty;
    if (cropStitch(empty, b, 0, 0, 2, 2).width != 0) {
        std::cerr << "cropStitch: pusty obraz powinien dac pusto\n";
        return false;
    }

    std::cout << "ok cropStitch na bufferach w pamieci\n";
    return true;
}

static bool testCropStitchSamples(const std::string& dir)
{
    ImageBuffer left, right;
    if (!loadImage(dir + "/para_same_a.bmp", left) || !loadImage(dir + "/para_same_b.bmp", right)) {
        std::cerr << "cropStitch samples: nie wczytalo pary\n";
        return false;
    }

    ImageBuffer s = cropStitch(left, right, 80, 60, 100, 80);
    const std::string outPath = tmpPath("stitch.bmp");
    if (s.width != 200 || s.height != 80 || !saveImage(outPath, s)) {
        std::cerr << "cropStitch samples: zly wynik albo zapis\n";
        return false;
    }

    ImageBuffer again;
    if (!loadImage(outPath, again) || !samePixels(s, again)) {
        std::cerr << "cropStitch samples: po zapisie inne piksele\n";
        return false;
    }

    std::cout << "ok cropStitch na sample + zapis BMP\n";
    return true;
}

static bool testFormats(const std::string& dir)
{
    ImageBuffer src;
    if (!loadImage(dir + "/para_diff_a.bmp", src)) {
        std::cerr << "formaty: nie wczytalo bmp\n";
        return false;
    }


    const std::string png = tmpPath("format.png");
    ImageBuffer fromPng;
    if (!saveImage(png, src) || !loadImage(png, fromPng) || !samePixels(src, fromPng)) {
        std::cerr << "formaty: png round-trip fail\n";
        return false;
    }


    const std::string jpg = tmpPath("format.jpg");
    ImageBuffer fromJpg;
    if (!saveImage(jpg, src) || !loadImage(jpg, fromJpg)
        || fromJpg.width != src.width || fromJpg.height != src.height) {
        std::cerr << "formaty: jpg round-trip fail\n";
        return false;
    }


    ImageBuffer pngSample, jpgSample;
    if (!loadImage(dir + "/para_same_a.png", pngSample) || pngSample.width != 320) {
        std::cerr << "formaty: nie wczytalo para_same_a.png\n";
        return false;
    }
    if (!loadImage(dir + "/para_same_b.jpg", jpgSample) || jpgSample.width != 320) {
        std::cerr << "formaty: nie wczytalo para_same_b.jpg\n";
        return false;
    }
    if (!loadImage(dir + "/para_diff_a.png", pngSample) || pngSample.width != 320) {
        std::cerr << "formaty: nie wczytalo para_diff_a.png\n";
        return false;
    }
    if (!loadImage(dir + "/para_diff_b.jpg", jpgSample) || jpgSample.width != 400) {
        std::cerr << "formaty: nie wczytalo para_diff_b.jpg\n";
        return false;
    }


    if (saveImage(tmpPath("format.xyz"), src)) {
        std::cerr << "formaty: .xyz nie powinno sie zapisac\n";
        return false;
    }

    std::cout << "ok formaty png/jpg\n";
    return true;
}

int main()
{
    const std::string dir = SAMPLES_DIR;
    const char* files[] = {
        "para_same_a.bmp",
        "para_same_b.bmp",
        "para_diff_a.bmp",
        "para_diff_b.bmp",
    };

    bool ok = true;
    for (const char* name : files) {
        if (!roundTrip(dir + "/" + name))
            ok = false;
    }

    if (!testDiffMemory())
        ok = false;
    if (!testDiffSamples(dir))
        ok = false;
    if (!testEdgeCases(dir))
        ok = false;
    if (!testCropStitchMemory())
        ok = false;
    if (!testCropStitchSamples(dir))
        ok = false;
    if (!testFormats(dir))
        ok = false;

    return ok ? 0 : 1;
}

