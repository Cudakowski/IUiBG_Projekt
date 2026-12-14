#pragma once

#include <string>
#include <vector>

struct ImageBuffer {
    int width = 0;
    int height = 0;
    std::vector<unsigned char> rgba;
};

bool loadImage(const std::string& path, ImageBuffer& out);
bool saveImage(const std::string& path, const ImageBuffer& img);

bool loadBmp(const std::string& path, ImageBuffer& out);
bool saveBmp(const std::string& path, const ImageBuffer& img);

ImageBuffer diff(const ImageBuffer& a, const ImageBuffer& b, float relativeScale = 1.0f);

ImageBuffer cropStitch(const ImageBuffer& a, const ImageBuffer& b,
                       int x, int y, int w, int h, float relativeScale = 1.0f);
