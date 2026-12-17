#pragma once

#include <cstdint>

// [TOOL] Reverse-Engineered from ACNL:WA (EUR Multi5, Title ID 0004000000198F00)
// Functions: Gfx_SetTevStageConstantColor (0x004F1C68), ResMaterial_BindTextureByName (0x004A4B5C)

namespace acnl::gfx {

#pragma pack(push, 1)

struct TevStageConstantColor {
    float r;
    float g;
    float b;
    float a;
};

// [TOOL] 0x004F1C68 & 0x004A4B5C: PICA200 Material Runtime Structure Layout
struct ResMaterialData {
    uint8_t  padding_00[0x74];           // +0x00: Header, flags, render states
    TevStageConstantColor tevColors[6];  // +0x74: 6 TevStage float RGBA colors (0x10 each = 0x60 bytes, +0x74..+0xD4)
    uint8_t  padding_d4[0x14];           // +0xD4: Additional combiner registers (+0xD4..+0xE8)
    uint32_t packedTevColors[6];         // +0xE8: 6 TevStage packed uint32 RGBA8 colors (+0xE8..+0x100)
    uint8_t  padding_100[0x174];         // +0x100: Texture coordinates, matrices, sampler states (+0x100..+0x274)
    int32_t  textureSamplerRelPtrs[3];   // +0x274: Rel pointers to 3 Texture Samplers (Sampler 0, 1, 2)
    uint8_t  padding_280[0x30];          // +0x280: Combiner mode registers (+0x280..+0x2B0)
    uint32_t textureHash;                // +0x2B0: Combined texture binding hash (XOR combination)
    uint8_t  padding_2b4[0x14];          // +0x2B4: Material flags (+0x2B4..+0x2C8)
    uint32_t dirtyFlags;                 // +0x2C8: Dirty flags (0 = needs update to GPU registers)
};

#pragma pack(pop)

} // namespace acnl::gfx
