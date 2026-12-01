#include "Utils.hpp"
#include <algorithm>
#include <cstring>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_NO_STDIO
#include "stb_image.h"

namespace Utils {
    Bitmap convertPNGToBitmap(const std::vector<uint8_t> & buffer, const size_t scaleWidth, const size_t scaleHeight) {
        Bitmap bitmap;
        bitmap.channels = 0;
        bitmap.width = 0;
        bitmap.height = 0;
        if (buffer.empty()) return bitmap;

        int w = 0, h = 0, comp = 0;
        unsigned char * img = stbi_load_from_memory(buffer.data(), static_cast<int>(buffer.size()), &w, &h, &comp, 4);
        if (!img || w <= 0 || h <= 0) {
            if (img) stbi_image_free(img);
            return bitmap;
        }

        bitmap.channels = 4;
        if (scaleWidth == 0 || scaleHeight == 0 || (static_cast<size_t>(w) == scaleWidth && static_cast<size_t>(h) == scaleHeight)) {
            bitmap.width = static_cast<unsigned int>(w);
            bitmap.height = static_cast<unsigned int>(h);
            size_t total = static_cast<size_t>(w) * static_cast<size_t>(h) * 4;
            bitmap.pixels.assign(img, img + total);
        } else {
            bitmap.width = static_cast<unsigned int>(scaleWidth);
            bitmap.height = static_cast<unsigned int>(scaleHeight);
            bitmap.pixels.resize(scaleWidth * scaleHeight * 4);
            double xRatio = (w > 1) ? static_cast<double>(w - 1) / static_cast<double>(scaleWidth) : 0.0;
            double yRatio = (h > 1) ? static_cast<double>(h - 1) / static_cast<double>(scaleHeight) : 0.0;

            for (size_t dy = 0; dy < scaleHeight; dy++) {
                double syf = yRatio * static_cast<double>(dy);
                int y0 = static_cast<int>(syf);
                int y1 = std::min(y0 + 1, h - 1);
                double yd = syf - y0;
                for (size_t dx = 0; dx < scaleWidth; dx++) {
                    double sxf = xRatio * static_cast<double>(dx);
                    int x0 = static_cast<int>(sxf);
                    int x1 = std::min(x0 + 1, w - 1);
                    double xd = sxf - x0;
                    const uint8_t * p00 = img + (static_cast<size_t>(y0) * w + x0) * 4;
                    const uint8_t * p10 = img + (static_cast<size_t>(y0) * w + x1) * 4;
                    const uint8_t * p01 = img + (static_cast<size_t>(y1) * w + x0) * 4;
                    const uint8_t * p11 = img + (static_cast<size_t>(y1) * w + x1) * 4;
                    uint8_t * dst = &bitmap.pixels[(dy * scaleWidth + dx) * 4];
                    for (int c = 0; c < 4; c++) {
                        double val = p00[c] * (1.0 - xd) * (1.0 - yd)
                                   + p10[c] * xd * (1.0 - yd)
                                   + p01[c] * (1.0 - xd) * yd
                                   + p11[c] * xd * yd;
                        dst[c] = static_cast<uint8_t>(std::clamp(val + 0.5, 0.0, 255.0));
                    }
                }
            }
        }

        stbi_image_free(img);
        return bitmap;
    }

    std::string secondsToHMS(unsigned int sec) {
        std::string str = "";
        int h = sec / 3600;
        if (h > 0) {
            str += std::to_string(h) + ":";
        }
        int m = ((sec / 60) % 60);
        if (str.length() > 0 && m < 10) {
            str += "0";
        }
        str += std::to_string(m) + ":";
        int s = sec % 60;
        if (s < 10) {
            str += "0";
        }
        str += std::to_string(s);
        return str;
    }
};
