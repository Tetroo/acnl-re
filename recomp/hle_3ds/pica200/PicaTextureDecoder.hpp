#pragma once

#include <cstdint>
#include <vector>
#include <cstring>
#include <algorithm>

namespace acnl::hle::pica200 {

// 3DS PICA200 / CGFX DMP Texture Format Constants (TXOB +0x20 format, +0x24 pixelType)
enum class PicaTextureFormat : uint32_t {
    RGBA_NATIVE_DMP      = 0x6752,
    RGB_NATIVE_DMP       = 0x6754,
    ALPHA_NATIVE_DMP     = 0x6756,
    LUMINANCE_NATIVE_DMP = 0x6757,
    LA_NATIVE_DMP        = 0x6758,
    HILO8_DMP            = 0x6759,
    ETC1                 = 0x675A,
    ETC1A4               = 0x675B,
    // Resolved compact formats
    RGBA8    = 0x0000,
    RGB8     = 0x0001,
    RGBA5551 = 0x0002,
    RGB565   = 0x0003,
    RGBA4    = 0x0004,
    LA8      = 0x0005,
    HILO8    = 0x0006,
    L8       = 0x0007,
    A8       = 0x0008,
    LA4      = 0x0009,
    L4       = 0x000A,
    A4       = 0x000B
};

class PicaTextureDecoder {
private:
    static inline constexpr int etc1LUT[8][4] = {
        { 2, 8, -2, -8 },
        { 5, 17, -5, -17 },
        { 9, 29, -9, -29 },
        { 13, 42, -13, -42 },
        { 18, 60, -18, -60 },
        { 24, 80, -24, -80 },
        { 33, 106, -33, -106 },
        { 47, 183, -47, -183 }
    };

    static inline constexpr int tileOrder[64] = {
        0,  1,  8,  9,  2,  3, 10, 11,
        16, 17, 24, 25, 18, 19, 26, 27,
        4,  5, 12, 13,  6,  7, 14, 15,
        20, 21, 28, 29, 22, 23, 30, 31,
        32, 33, 40, 41, 34, 35, 42, 43,
        48, 49, 56, 57, 50, 51, 58, 59,
        36, 37, 44, 45, 38, 39, 46, 47,
        52, 53, 60, 61, 54, 55, 62, 63
    };

    static inline uint8_t clamp8(int val) {
        if (val < 0) return 0;
        if (val > 255) return 255;
        return static_cast<uint8_t>(val);
    }

    struct ColorRGB { uint8_t r, g, b; };

    static inline ColorRGB etc1Pixel(uint32_t r, uint32_t g, uint32_t b, int x, int y, uint32_t blockBottom, uint32_t table) {
        int index = x * 4 + y;
        uint32_t msb = blockBottom << 1;
        int code = (index < 8)
            ? (((blockBottom >> (index + 24)) & 1) + ((msb >> (index + 8)) & 2))
            : (((blockBottom >> (index + 8)) & 1) + ((msb >> (index - 8)) & 2));

        int delta = etc1LUT[table][code];
        return { clamp8(static_cast<int>(r) + delta),
                 clamp8(static_cast<int>(g) + delta),
                 clamp8(static_cast<int>(b) + delta) };
    }

    static inline void etc1DecodeBlock(const uint8_t* blockData, uint8_t* outRgba) {
        uint32_t blockTop = static_cast<uint32_t>(blockData[0]) |
                           (static_cast<uint32_t>(blockData[1]) << 8) |
                           (static_cast<uint32_t>(blockData[2]) << 16) |
                           (static_cast<uint32_t>(blockData[3]) << 24);

        uint32_t blockBottom = static_cast<uint32_t>(blockData[4]) |
                              (static_cast<uint32_t>(blockData[5]) << 8) |
                              (static_cast<uint32_t>(blockData[6]) << 16) |
                              (static_cast<uint32_t>(blockData[7]) << 24);

        bool flip = (blockTop & 0x01000000) != 0;
        bool diff = (blockTop & 0x02000000) != 0;

        uint32_t r1, g1, b1, r2, g2, b2;
        if (diff) {
            r1 = blockTop & 0xf8;
            g1 = (blockTop & 0xf800) >> 8;
            b1 = (blockTop & 0xf80000) >> 16;
            int dr = static_cast<int>(blockTop & 7); if (dr >= 4) dr -= 8;
            int dg = static_cast<int>((blockTop >> 8) & 7); if (dg >= 4) dg -= 8;
            int db = static_cast<int>((blockTop >> 16) & 7); if (db >= 4) db -= 8;
            r2 = static_cast<uint32_t>(static_cast<int>(r1 >> 3) + dr);
            g2 = static_cast<uint32_t>(static_cast<int>(g1 >> 3) + dg);
            b2 = static_cast<uint32_t>(static_cast<int>(b1 >> 3) + db);
            r1 |= (r1 >> 5); g1 |= (g1 >> 5); b1 |= (b1 >> 5);
            r2 = ((r2 & 0x1f) << 3) | ((r2 & 0x1f) >> 2);
            g2 = ((g2 & 0x1f) << 3) | ((g2 & 0x1f) >> 2);
            b2 = ((b2 & 0x1f) << 3) | ((b2 & 0x1f) >> 2);
        } else {
            r1 = blockTop & 0xf0; g1 = (blockTop & 0xf000) >> 8; b1 = (blockTop & 0xf00000) >> 16;
            r2 = (blockTop & 0xf) << 4; g2 = (blockTop & 0xf00) >> 4; b2 = (blockTop & 0xf0000) >> 12;
            r1 |= (r1 >> 4); g1 |= (g1 >> 4); b1 |= (b1 >> 4);
            r2 |= (r2 >> 4); g2 |= (g2 >> 4); b2 |= (b2 >> 4);
        }

        uint32_t table1 = (blockTop >> 29) & 7;
        uint32_t table2 = (blockTop >> 26) & 7;

        if (!flip) {
            for (int y = 0; y <= 3; ++y) {
                for (int x = 0; x <= 1; ++x) {
                    ColorRGB c1 = etc1Pixel(r1, g1, b1, x, y, blockBottom, table1);
                    ColorRGB c2 = etc1Pixel(r2, g2, b2, x + 2, y, blockBottom, table2);
                    int off1 = (y * 4 + x) * 4;
                    outRgba[off1 + 0] = c1.r; outRgba[off1 + 1] = c1.g; outRgba[off1 + 2] = c1.b;
                    int off2 = (y * 4 + x + 2) * 4;
                    outRgba[off2 + 0] = c2.r; outRgba[off2 + 1] = c2.g; outRgba[off2 + 2] = c2.b;
                }
            }
        } else {
            for (int y = 0; y <= 1; ++y) {
                for (int x = 0; x <= 3; ++x) {
                    ColorRGB c1 = etc1Pixel(r1, g1, b1, x, y, blockBottom, table1);
                    ColorRGB c2 = etc1Pixel(r2, g2, b2, x, y + 2, blockBottom, table2);
                    int off1 = (y * 4 + x) * 4;
                    outRgba[off1 + 0] = c1.r; outRgba[off1 + 1] = c1.g; outRgba[off1 + 2] = c1.b;
                    int off2 = ((y + 2) * 4 + x) * 4;
                    outRgba[off2 + 0] = c2.r; outRgba[off2 + 1] = c2.g; outRgba[off2 + 2] = c2.b;
                }
            }
        }
    }

public:
    static PicaTextureFormat resolveFormat(uint32_t format, uint32_t pixelType, size_t dataSize, uint32_t width, uint32_t height) {
        size_t px = static_cast<size_t>(width) * height;
        switch (format) {
            case 0x675A: return PicaTextureFormat::ETC1;
            case 0x675B: return PicaTextureFormat::ETC1A4;
            case 0x6752: // GL_RGBA_NATIVE_DMP
                if (pixelType == 0x8033) return PicaTextureFormat::RGBA4;
                if (pixelType == 0x8034) return PicaTextureFormat::RGBA5551;
                if (pixelType == 0x1401) return PicaTextureFormat::RGBA8;
                if (dataSize >= px * 4) return PicaTextureFormat::RGBA8;
                if (dataSize == px * 2) return PicaTextureFormat::RGBA4;
                if (dataSize == px * 3) return PicaTextureFormat::RGB8;
                return PicaTextureFormat::RGBA8;
            case 0x6754: // GL_RGB_NATIVE_DMP
                if (pixelType == 0x8363) return PicaTextureFormat::RGB565;
                if (pixelType == 0x1401) return PicaTextureFormat::RGB8;
                if (dataSize == px * 2) return PicaTextureFormat::RGB565;
                return PicaTextureFormat::RGB8;
            case 0x6756: return (pixelType == 0x6761) ? PicaTextureFormat::A4 : PicaTextureFormat::A8;
            case 0x6757: return (pixelType == 0x6761) ? PicaTextureFormat::L4 : PicaTextureFormat::L8;
            case 0x6758: return (pixelType == 0x6760) ? PicaTextureFormat::LA4 : PicaTextureFormat::LA8;
            case 0x6759: return PicaTextureFormat::HILO8;
            default: return static_cast<PicaTextureFormat>(format);
        }
    }

    static std::vector<uint8_t> decode(const uint8_t* data, size_t dataSize, uint32_t width, uint32_t height, uint32_t format, uint32_t pixelType = 0) {
        if (width == 0 || height == 0 || !data) return {};
        std::vector<uint8_t> output(static_cast<size_t>(width) * height * 4, 0);
        PicaTextureFormat resolved = resolveFormat(format, pixelType, dataSize, width, height);

        const uint32_t tilesX = std::max(1u, (width + 7) / 8);
        const uint32_t tilesY = std::max(1u, (height + 7) / 8);

        if (resolved == PicaTextureFormat::ETC1 || resolved == PicaTextureFormat::ETC1A4) {
            bool hasAlpha = (resolved == PicaTextureFormat::ETC1A4);
            size_t inOffset = 0;
            const int subBlocks[4][2] = { {0, 0}, {1, 0}, {0, 1}, {1, 1} };

            for (uint32_t my = 0; my < tilesY; ++my) {
                for (uint32_t mx = 0; mx < tilesX; ++mx) {
                    for (int sb = 0; sb < 4; ++sb) {
                        uint32_t bx = mx * 2 + subBlocks[sb][0];
                        uint32_t by = my * 2 + subBlocks[sb][1];
                        uint8_t alphaBlock[8];
                        uint8_t colorBytes[8];

                        if (hasAlpha) {
                            if (inOffset + 16 > dataSize) return output;
                            std::memcpy(alphaBlock, data + inOffset, 8);
                            for (int i = 0; i < 8; ++i) colorBytes[7 - i] = data[inOffset + 8 + i];
                            inOffset += 16;
                        } else {
                            if (inOffset + 8 > dataSize) return output;
                            std::memset(alphaBlock, 0xFF, 8);
                            for (int i = 0; i < 8; ++i) colorBytes[7 - i] = data[inOffset + i];
                            inOffset += 8;
                        }

                        uint8_t colorBlock[64];
                        etc1DecodeBlock(colorBytes, colorBlock);

                        bool toggle = false;
                        int aIdx = 0;
                        for (int tx = 0; tx < 4; ++tx) {
                            for (int ty = 0; ty < 4; ++ty) {
                                uint32_t px = bx * 4 + tx;
                                uint32_t py = by * 4 + ty;
                                uint8_t aVal = 0xFF;
                                if (hasAlpha) {
                                    uint8_t aNib = toggle ? ((alphaBlock[aIdx++] >> 4) & 0x0F) : (alphaBlock[aIdx] & 0x0F);
                                    toggle = !toggle;
                                    aVal = static_cast<uint8_t>((aNib << 4) | aNib);
                                }
                                if (px < width && py < height) {
                                    size_t destOff = (static_cast<size_t>(py) * width + px) * 4;
                                    size_t srcOff = (ty * 4 + tx) * 4;
                                    output[destOff + 0] = colorBlock[srcOff + 0];
                                    output[destOff + 1] = colorBlock[srcOff + 1];
                                    output[destOff + 2] = colorBlock[srcOff + 2];
                                    output[destOff + 3] = aVal;
                                }
                            }
                        }
                    }
                }
            }
            return output;
        }

        size_t inOffset = 0;
        bool toggle = false;

        for (uint32_t tY = 0; tY < tilesY; ++tY) {
            for (uint32_t tX = 0; tX < tilesX; ++tX) {
                for (int pixel = 0; pixel < 64; ++pixel) {
                    int x = tileOrder[pixel] % 8;
                    int y = (tileOrder[pixel] - x) / 8;
                    uint32_t px = tX * 8 + x;
                    uint32_t py = tY * 8 + y;
                    bool inBounds = (px < width && py < height);
                    size_t outputOffset = inBounds ? ((static_cast<size_t>(py) * width + px) * 4) : 0;

                    uint8_t r = 0, g = 0, b = 0, a = 255;
                    switch (resolved) {
                        case PicaTextureFormat::RGBA8:
                            if (inOffset + 4 > dataSize) return output;
                            r = data[inOffset + 3]; g = data[inOffset + 2]; b = data[inOffset + 1]; a = data[inOffset + 0];
                            inOffset += 4; break;
                        case PicaTextureFormat::RGB8:
                            if (inOffset + 3 > dataSize) return output;
                            r = data[inOffset + 2]; g = data[inOffset + 1]; b = data[inOffset + 0]; a = 0xFF;
                            inOffset += 3; break;
                        case PicaTextureFormat::RGBA4: {
                            if (inOffset + 2 > dataSize) return output;
                            uint16_t pix = static_cast<uint16_t>(data[inOffset] | (data[inOffset + 1] << 8));
                            uint8_t r4 = (pix >> 12) & 0xF, g4 = (pix >> 8) & 0xF, b4 = (pix >> 4) & 0xF, a4 = pix & 0xF;
                            r = (r4 << 4) | r4; g = (g4 << 4) | g4; b = (b4 << 4) | b4; a = (a4 << 4) | a4;
                            inOffset += 2; break;
                        }
                        case PicaTextureFormat::RGB565: {
                            if (inOffset + 2 > dataSize) return output;
                            uint16_t pix = static_cast<uint16_t>(data[inOffset] | (data[inOffset + 1] << 8));
                            uint8_t r5 = (pix >> 11) & 0x1F, g6 = (pix >> 5) & 0x3F, b5 = pix & 0x1F;
                            r = (r5 << 3) | (r5 >> 2); g = (g6 << 2) | (g6 >> 4); b = (b5 << 3) | (b5 >> 2); a = 0xFF;
                            inOffset += 2; break;
                        }
                        case PicaTextureFormat::RGBA5551: {
                            if (inOffset + 2 > dataSize) return output;
                            uint16_t pix = static_cast<uint16_t>(data[inOffset] | (data[inOffset + 1] << 8));
                            uint8_t r5 = (pix >> 11) & 0x1F, g5 = (pix >> 6) & 0x1F, b5 = (pix >> 1) & 0x1F;
                            r = (r5 << 3) | (r5 >> 2); g = (g5 << 3) | (g5 >> 2); b = (b5 << 3) | (b5 >> 2); a = (pix & 1) ? 0xFF : 0x00;
                            inOffset += 2; break;
                        }
                        case PicaTextureFormat::LA8:
                            if (inOffset + 2 > dataSize) return output;
                            a = data[inOffset]; r = g = b = data[inOffset + 1];
                            inOffset += 2; break;
                        case PicaTextureFormat::HILO8:
                            if (inOffset + 2 > dataSize) return output;
                            r = data[inOffset + 1]; g = data[inOffset]; b = 0xFF; a = 0xFF;
                            inOffset += 2; break;
                        case PicaTextureFormat::L8:
                            if (inOffset >= dataSize) return output;
                            r = g = b = data[inOffset++]; a = 0xFF; break;
                        case PicaTextureFormat::A8:
                            if (inOffset >= dataSize) return output;
                            r = g = b = 0xFF; a = data[inOffset++]; break;
                        case PicaTextureFormat::LA4: {
                            if (inOffset >= dataSize) return output;
                            uint8_t byte = data[inOffset++];
                            uint8_t l4 = (byte >> 4) & 0xF, a4 = byte & 0xF;
                            r = g = b = (l4 << 4) | l4; a = (a4 << 4) | a4; break;
                        }
                        case PicaTextureFormat::L4: {
                            if (inOffset >= dataSize) return output;
                            uint8_t l4 = toggle ? ((data[inOffset++] >> 4) & 0xF) : (data[inOffset] & 0xF);
                            toggle = !toggle;
                            r = g = b = (l4 << 4) | l4; a = 0xFF; break;
                        }
                        case PicaTextureFormat::A4: {
                            if (inOffset >= dataSize) return output;
                            uint8_t a4 = toggle ? ((data[inOffset++] >> 4) & 0xF) : (data[inOffset] & 0xF);
                            toggle = !toggle;
                            r = g = b = 0xFF; a = (a4 << 4) | a4; break;
                        }
                        default: break;
                    }
                    if (inBounds) {
                        output[outputOffset + 0] = r;
                        output[outputOffset + 1] = g;
                        output[outputOffset + 2] = b;
                        output[outputOffset + 3] = a;
                    }
                }
            }
        }
        return output;
    }
};

} // namespace acnl::hle::pica200
