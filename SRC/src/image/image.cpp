#include "image.h"

#include <SFML/Graphics/Image.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

static bool validBuffer(const ImageBuffer& img)
{
    if (img.width <= 0 || img.height <= 0)
        return false;
    const std::size_t n = static_cast<std::size_t>(img.width) * static_cast<std::size_t>(img.height) * 4;
    return img.rgba.size() >= n;
}

bool loadImage(const std::string& path, ImageBuffer& out)
{
    if (path.empty())
        return false;

    sf::Image img;
    if (!img.loadFromFile(path))
        return false;

    const auto size = img.getSize();
    if (size.x == 0 || size.y == 0)
        return false;

    const std::uint8_t* pixels = img.getPixelsPtr();
    if (!pixels)
        return false;

    out.width = static_cast<int>(size.x);
    out.height = static_cast<int>(size.y);
    const std::size_t n = static_cast<std::size_t>(out.width) * static_cast<std::size_t>(out.height) * 4;
    out.rgba.assign(pixels, pixels + n);
    return true;
}

bool saveImage(const std::string& path, const ImageBuffer& img)
{
    if (path.empty())
        return false;
    if (!validBuffer(img))
        return false;

    sf::Image out(
        sf::Vector2u(static_cast<unsigned>(img.width), static_cast<unsigned>(img.height)),
        img.rgba.data());

    return out.saveToFile(path);
}

bool loadBmp(const std::string& path, ImageBuffer& out)
{
    return loadImage(path, out);
}

bool saveBmp(const std::string& path, const ImageBuffer& img)
{
    return saveImage(path, img);
}

ImageBuffer diff(const ImageBuffer& a, const ImageBuffer& b, float relativeScale)
{
    ImageBuffer out;

    if (!validBuffer(a) || !validBuffer(b) || relativeScale <= 0.f)
        return out;

    const std::size_t n = static_cast<std::size_t>(a.width) * static_cast<std::size_t>(a.height) * 4;
    out.width = a.width;
    out.height = a.height;
    out.rgba.resize(n);

    if (a.width == b.width && a.height == b.height
        && std::fabs(relativeScale - 1.f) < 1e-6f) {
        for (std::size_t i = 0; i < n; i += 4) {
            out.rgba[i] = static_cast<unsigned char>(
                std::abs(static_cast<int>(a.rgba[i]) - static_cast<int>(b.rgba[i])));
            out.rgba[i + 1] = static_cast<unsigned char>(
                std::abs(static_cast<int>(a.rgba[i + 1]) - static_cast<int>(b.rgba[i + 1])));
            out.rgba[i + 2] = static_cast<unsigned char>(
                std::abs(static_cast<int>(a.rgba[i + 2]) - static_cast<int>(b.rgba[i + 2])));
            out.rgba[i + 3] = 255;
        }
        return out;
    }

    const float cxA = static_cast<float>(a.width) * 0.5f;
    const float cyA = static_cast<float>(a.height) * 0.5f;
    const float cxB = static_cast<float>(b.width) * 0.5f;
    const float cyB = static_cast<float>(b.height) * 0.5f;

    for (int y = 0; y < a.height; ++y) {
        for (int x = 0; x < a.width; ++x) {
            const int xb = static_cast<int>(std::lround(
                (static_cast<float>(x) - cxA) / relativeScale + cxB));
            const int yb = static_cast<int>(std::lround(
                (static_cast<float>(y) - cyA) / relativeScale + cyB));

            unsigned char br = 0, bg = 0, bb = 0;
            if (xb >= 0 && yb >= 0 && xb < b.width && yb < b.height) {
                const std::size_t si =
                    (static_cast<std::size_t>(yb) * static_cast<std::size_t>(b.width)
                     + static_cast<std::size_t>(xb)) * 4;
                br = b.rgba[si];
                bg = b.rgba[si + 1];
                bb = b.rgba[si + 2];
            }

            const std::size_t di =
                (static_cast<std::size_t>(y) * static_cast<std::size_t>(a.width)
                 + static_cast<std::size_t>(x)) * 4;
            out.rgba[di] = static_cast<unsigned char>(
                std::abs(static_cast<int>(a.rgba[di]) - static_cast<int>(br)));
            out.rgba[di + 1] = static_cast<unsigned char>(
                std::abs(static_cast<int>(a.rgba[di + 1]) - static_cast<int>(bg)));
            out.rgba[di + 2] = static_cast<unsigned char>(
                std::abs(static_cast<int>(a.rgba[di + 2]) - static_cast<int>(bb)));
            out.rgba[di + 3] = 255;
        }
    }

    return out;
}

ImageBuffer cropStitch(const ImageBuffer& a, const ImageBuffer& b,
                       int x, int y, int w, int h, float relativeScale)
{
    ImageBuffer out;

    if (!validBuffer(a) || !validBuffer(b) || relativeScale <= 0.f)
        return out;
    if (w <= 0 || h <= 0)
        return out;

    const int x0 = std::max(x, 0);
    const int y0 = std::max(y, 0);
    const int x1 = std::min(x + w, a.width);
    const int y1 = std::min(y + h, a.height);
    if (x1 <= x0 || y1 <= y0)
        return out;

    const int cw = x1 - x0;
    const int ch = y1 - y0;

    out.width = cw * 2;
    out.height = ch;
    out.rgba.resize(static_cast<std::size_t>(out.width) * static_cast<std::size_t>(out.height) * 4);

    const bool sameCoords = (a.width == b.width && a.height == b.height
                             && std::fabs(relativeScale - 1.f) < 1e-6f);

    const float cxA = static_cast<float>(a.width) * 0.5f;
    const float cyA = static_cast<float>(a.height) * 0.5f;
    const float cxB = static_cast<float>(b.width) * 0.5f;
    const float cyB = static_cast<float>(b.height) * 0.5f;

    for (int row = 0; row < ch; ++row) {
        for (int col = 0; col < cw; ++col) {
            const int xa = x0 + col;
            const int ya = y0 + row;
            const std::size_t srcA =
                (static_cast<std::size_t>(ya) * static_cast<std::size_t>(a.width)
                 + static_cast<std::size_t>(xa)) * 4;
            const std::size_t dstL =
                (static_cast<std::size_t>(row) * static_cast<std::size_t>(out.width)
                 + static_cast<std::size_t>(col)) * 4;
            const std::size_t dstR = dstL + static_cast<std::size_t>(cw) * 4;

            out.rgba[dstL] = a.rgba[srcA];
            out.rgba[dstL + 1] = a.rgba[srcA + 1];
            out.rgba[dstL + 2] = a.rgba[srcA + 2];
            out.rgba[dstL + 3] = a.rgba[srcA + 3];

            int xb = xa;
            int yb = ya;
            if (!sameCoords) {
                xb = static_cast<int>(std::lround(
                    (static_cast<float>(xa) - cxA) / relativeScale + cxB));
                yb = static_cast<int>(std::lround(
                    (static_cast<float>(ya) - cyA) / relativeScale + cyB));
            }

            if (xb >= 0 && yb >= 0 && xb < b.width && yb < b.height) {
                const std::size_t srcB =
                    (static_cast<std::size_t>(yb) * static_cast<std::size_t>(b.width)
                     + static_cast<std::size_t>(xb)) * 4;
                out.rgba[dstR] = b.rgba[srcB];
                out.rgba[dstR + 1] = b.rgba[srcB + 1];
                out.rgba[dstR + 2] = b.rgba[srcB + 2];
                out.rgba[dstR + 3] = b.rgba[srcB + 3];
            } else {
                out.rgba[dstR] = 0;
                out.rgba[dstR + 1] = 0;
                out.rgba[dstR + 2] = 0;
                out.rgba[dstR + 3] = 255;
            }
        }
    }

    return out;
}
