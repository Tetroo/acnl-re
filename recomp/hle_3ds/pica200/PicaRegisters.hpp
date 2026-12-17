#pragma once

#include <cstdint>

namespace acnl::hle::pica200 {

// PICA200 TEV Source IDs (verified against Gfx_Material_EmitTevStages @ 0x004B8480)
enum class TevSource : uint32_t {
    PrimaryColor           = 0x0,
    FragmentPrimaryColor   = 0x1,
    FragmentSecondaryColor = 0x2,
    Texture0               = 0x3,
    Texture1               = 0x4,
    Texture2               = 0x5,
    Texture3               = 0x6,
    PreviousBuffer         = 0xD,
    Constant               = 0xE,
    Previous               = 0xF
};

// PICA200 TEV Color Operands
enum class TevColorOp : uint32_t {
    Color           = 0x0,
    OneMinusColor   = 0x1,
    Alpha           = 0x2,
    OneMinusAlpha   = 0x3,
    Red             = 0x4,
    OneMinusRed     = 0x5,
    Green           = 0x8,
    OneMinusGreen   = 0x9,
    Blue            = 0xC,
    OneMinusBlue    = 0xD
};

// PICA200 TEV Alpha Operands
enum class TevAlphaOp : uint32_t {
    Alpha         = 0x0,
    OneMinusAlpha = 0x1,
    Red           = 0x2,
    OneMinusRed   = 0x3,
    Green         = 0x4,
    OneMinusGreen = 0x5,
    Blue          = 0x6,
    OneMinusBlue  = 0x7
};

// PICA200 TEV Combine Modes
enum class TevCombineOp : uint32_t {
    Replace     = 0x0,
    Modulate    = 0x1,
    Add         = 0x2,
    AddSigned   = 0x3,
    Interpolate = 0x4,
    Subtract    = 0x5,
    Dot3_RGB    = 0x6,
    Dot3_RGBA   = 0x7,
    MultAdd     = 0x8,
    AddMult     = 0x9
};

// PICA200 Alpha Test Compare Functions (GPUREG_FRAGOP_ALPHA_TEST 0x0104)
enum class TestFunc : uint32_t {
    Never    = 0,
    Always   = 1,
    Equal    = 2,
    NotEqual = 3,
    Less     = 4,
    LEqual   = 5,
    Greater  = 6,
    GEqual   = 7
};

// PICA200 Texture Wrap Modes
enum class TextureWrap : uint32_t {
    ClampToEdge   = 0,
    ClampToBorder = 1,
    Repeat        = 2,
    MirroredRepeat= 3
};

// PICA200 Culling Mode (MTOB / GPUREG_FACECULLING_CONFIG 0x0040)
enum class CullMode : uint32_t {
    Never    = 0,
    FrontCCW = 1,
    BackCCW  = 2
};

struct TevStageConfig {
    uint32_t srcRgb[3]    = { 15, 15, 15 }; // Default pass-through: Previous
    uint32_t opRgb[3]     = { 0, 0, 0 };
    uint32_t combineRgb   = 0; // Replace
    uint32_t scaleRgb     = 1; // 1, 2, or 4

    uint32_t srcAlpha[3]  = { 15, 15, 15 }; // Default pass-through: Previous
    uint32_t opAlpha[3]   = { 0, 0, 0 };
    uint32_t combineAlpha = 0; // Replace
    uint32_t scaleAlpha   = 1; // 1, 2, or 4

    float constColor[4]   = { 0.0f, 0.0f, 0.0f, 0.0f };
    bool  writeBufferRgb  = false;
    bool  writeBufferAlpha= false;
};

struct TexCoordConfig {
    uint32_t sourceCoord = 0; // 0 = UV0, 1 = UV1
    float matRow0[3] = { 1.0f, 0.0f, 0.0f }; // m00, m01, m03
    float matRow1[3] = { 0.0f, 1.0f, 0.0f }; // m10, m11, m13
};

struct LutSlotConfig {
    bool enabled = false;
    uint32_t inputSelect = 0; // 0=NH, 1=VH, 2=NV, 3=LN, 4=SP, 5=CP
    uint32_t scaleId = 0;     // 0=1.0, 1=2.0, 2=4.0, 3=8.0, 6=0.25, 7=0.5
};

struct PicaMaterialState {
    TevStageConfig stages[6];
    TexCoordConfig texCoords[3];
    LutSlotConfig  lutD0;
    LutSlotConfig  lutD1;
    float texEnvBufferColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

    // Fragment Lighting / Material Colors
    float emission[4]  = { 0.0f, 0.0f, 0.0f, 0.0f };
    float ambient[4]   = { 0.5f, 0.5f, 0.5f, 1.0f };
    float diffuse[4]   = { 1.0f, 1.0f, 1.0f, 1.0f };
    float specular0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float specular1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    bool  enableFragmentLighting = false;

    // FragOp (0x0104, 0x0100, 0x0040)
    bool     alphaTestEnable = false;
    TestFunc alphaTestFunc   = TestFunc::Always;
    float    alphaTestRef    = 0.0f;

    bool     blendEnable     = false;
    uint32_t blendSrcRgb     = 6; // GL_SRC_ALPHA
    uint32_t blendDstRgb     = 7; // GL_ONE_MINUS_SRC_ALPHA
    uint32_t blendEqRgb      = 0; // ADD

    CullMode cullMode        = CullMode::BackCCW;
};

} // namespace acnl::hle::pica200
