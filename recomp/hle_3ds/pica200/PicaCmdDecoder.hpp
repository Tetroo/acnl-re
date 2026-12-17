#pragma once

#include "PicaRegisters.hpp"
#include <cstdint>
#include <cstddef>

namespace acnl::hle::pica200 {

// Decodes native DMP/PICA200 GPU command lists embedded inside CGFX (MTOB, SHDR, Sampler).
class PicaCmdDecoder {
public:
    struct SamplerConfig {
        TextureWrap wrapS = TextureWrap::Repeat;
        TextureWrap wrapT = TextureWrap::Repeat;
        bool magLinear = true;
        bool minLinear = true;
    };

    static void decodeTevStageReg(uint32_t regId, uint32_t val, PicaMaterialState& state) {
        int stage = -1;
        uint32_t offset = 0;
        if (regId >= 0x00C0 && regId <= 0x00C4) { stage = 0; offset = regId - 0x00C0; }
        else if (regId >= 0x00C8 && regId <= 0x00CC) { stage = 1; offset = regId - 0x00C8; }
        else if (regId >= 0x00D0 && regId <= 0x00D4) { stage = 2; offset = regId - 0x00D0; }
        else if (regId >= 0x00D8 && regId <= 0x00DC) { stage = 3; offset = regId - 0x00D8; }
        else if (regId >= 0x00F0 && regId <= 0x00F4) { stage = 4; offset = regId - 0x00F0; }
        else if (regId >= 0x00F8 && regId <= 0x00FC) { stage = 5; offset = regId - 0x00F8; }

        if (stage >= 0 && stage < 6) {
            TevStageConfig& s = state.stages[stage];
            switch (offset) {
                case 0: // SOURCE
                    s.srcRgb[0]   = (val >> 0)  & 0xF;
                    s.srcRgb[1]   = (val >> 4)  & 0xF;
                    s.srcRgb[2]   = (val >> 8)  & 0xF;
                    s.srcAlpha[0] = (val >> 16) & 0xF;
                    s.srcAlpha[1] = (val >> 20) & 0xF;
                    s.srcAlpha[2] = (val >> 24) & 0xF;
                    break;
                case 1: // OPERAND
                    s.opRgb[0]   = (val >> 0)  & 0xF;
                    s.opRgb[1]   = (val >> 4)  & 0xF;
                    s.opRgb[2]   = (val >> 8)  & 0xF;
                    s.opAlpha[0] = (val >> 12) & 0x7;
                    s.opAlpha[1] = (val >> 16) & 0x7;
                    s.opAlpha[2] = (val >> 20) & 0x7;
                    break;
                case 2: // COMBINER
                    s.combineRgb   = (val >> 0)  & 0xF;
                    s.combineAlpha = (val >> 16) & 0xF;
                    break;
                case 3: // COLOR (RGBA8)
                    s.constColor[0] = ((val >> 0)  & 0xFF) / 255.0f;
                    s.constColor[1] = ((val >> 8)  & 0xFF) / 255.0f;
                    s.constColor[2] = ((val >> 16) & 0xFF) / 255.0f;
                    s.constColor[3] = ((val >> 24) & 0xFF) / 255.0f;
                    break;
                case 4: { // SCALE
                    uint32_t scRgb = (val >> 0) & 0x3;
                    uint32_t scA   = (val >> 16) & 0x3;
                    s.scaleRgb   = (scRgb == 1) ? 2 : ((scRgb == 2) ? 4 : 1);
                    s.scaleAlpha = (scA == 1)   ? 2 : ((scA == 2)   ? 4 : 1);
                    break;
                }
            }
            return;
        }

        if (regId == 0x00E0) { // GPUREG_TEXENV_UPDATE_BUFFER (bits 8..11 = stage 0..3 RGB in CGFX SHDR)
            for (int i = 0; i < 4; ++i) {
                state.stages[i].writeBufferRgb   = ((val >> (8 + i)) & 1) != 0;
                state.stages[i].writeBufferAlpha = ((val >> (12 + i)) & 1) != 0;
            }
        } else if (regId == 0x00FD) { // GPUREG_TEXENV_BUFFER_COLOR
            state.texEnvBufferColor[0] = ((val >> 0)  & 0xFF) / 255.0f;
            state.texEnvBufferColor[1] = ((val >> 8)  & 0xFF) / 255.0f;
            state.texEnvBufferColor[2] = ((val >> 16) & 0xFF) / 255.0f;
            state.texEnvBufferColor[3] = ((val >> 24) & 0xFF) / 255.0f;
        } else if (regId == 0x0040) { // GPUREG_FACECULLING_CONFIG
            uint32_t c = val & 0x3;
            state.cullMode = (c == 1) ? CullMode::FrontCCW : ((c == 2) ? CullMode::BackCCW : CullMode::Never);
        } else if (regId == 0x0104) { // GPUREG_FRAGOP_ALPHA_TEST
            state.alphaTestEnable = (val & 0x1) != 0;
            state.alphaTestFunc   = static_cast<TestFunc>((val >> 4) & 0x7);
            state.alphaTestRef    = ((val >> 8) & 0xFF) / 255.0f;
        } else if (regId == 0x0100) { // GPUREG_COLOR_OPERATION
            state.blendEnable = ((val >> 8) & 0x1) != 0;
        } else if (regId == 0x0101) { // GPUREG_BLEND_FUNC
            state.blendEqRgb  = (val >> 0) & 0x7;
            state.blendSrcRgb = (val >> 16) & 0xF;
            state.blendDstRgb = (val >> 20) & 0xF;
        } else if (regId == 0x01C0 || regId == 0x01C2) {
            state.enableFragmentLighting = true;
        }
    }

    static void decodeTevStageFixed(int stage, const uint32_t cmd6[6], const float* mtobConstRgba, PicaMaterialState& state) {
        if (stage < 0 || stage >= 6) return;
        // cmd6[0]=SOURCE, cmd6[1]=header, cmd6[2]=OPERAND, cmd6[3]=COMBINER, cmd6[4]=COLOR, cmd6[5]=SCALE
        static constexpr uint32_t baseRegs[6] = { 0x00C0, 0x00C8, 0x00D0, 0x00D8, 0x00F0, 0x00F8 };
        uint32_t base = baseRegs[stage];
        decodeTevStageReg(base + 0, cmd6[0], state);
        decodeTevStageReg(base + 1, cmd6[2], state);
        decodeTevStageReg(base + 2, cmd6[3], state);
        decodeTevStageReg(base + 3, cmd6[4], state);
        decodeTevStageReg(base + 4, cmd6[5], state);
        if (mtobConstRgba != nullptr) {
            for (int c = 0; c < 4; ++c) {
                state.stages[stage].constColor[c] = mtobConstRgba[c];
            }
        }
    }

    static void decodeSamplerReg(uint32_t regId, uint32_t val, SamplerConfig& sampler) {
        if (regId == 0x0083 || regId == 0x0093 || regId == 0x009B) {
            // GPUREG_TEXUNITx_PARAM
            sampler.magLinear = ((val >> 1) & 1) != 0;
            sampler.minLinear = ((val >> 2) & 1) != 0;
            sampler.wrapT = static_cast<TextureWrap>((val >> 8) & 0x3);
            sampler.wrapS = static_cast<TextureWrap>((val >> 12) & 0x3);
        }
    }

    static void executeStream(const uint32_t* words, size_t wordCount, PicaMaterialState& state, SamplerConfig* outSampler = nullptr) {
        size_t i = 0;
        while (i + 1 < wordCount) {
            uint32_t param0 = words[i];
            uint32_t hdr    = words[i + 1];
            uint32_t regId  = hdr & 0xFFFF;
            uint32_t extra  = (hdr >> 20) & 0xFF;
            bool consec     = (hdr & 0x80000000u) != 0;

            if (regId == 0 || (i + 2 + extra) > wordCount) break;

            decodeTevStageReg(regId, param0, state);
            if (outSampler) decodeSamplerReg(regId, param0, *outSampler);

            for (uint32_t p = 0; p < extra; ++p) {
                uint32_t curReg = consec ? (regId + 1 + p) : regId;
                uint32_t val = words[i + 2 + p];
                decodeTevStageReg(curReg, val, state);
                if (outSampler) decodeSamplerReg(curReg, val, *outSampler);
            }

            size_t step = 2 + extra + (extra & 1);
            i += step;
        }
    }
};

} // namespace acnl::hle::pica200
