#pragma once

#include "../../hle_3ds/pica200/PicaTextureDecoder.hpp"
#include "../../hle_3ds/pica200/PicaCmdDecoder.hpp"
#include <cstdint>
#include <cstring>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>

namespace acnl::nw::cgfx {

struct CgfxVertex {
    float pos[3]   = { 0.0f, 0.0f, 0.0f };
    float norm[3]  = { 0.0f, 1.0f, 0.0f };
    float color[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float uv0[2]   = { 0.0f, 0.0f };
    float uv1[2]   = { 0.0f, 0.0f };
};

struct CgfxTexture {
    std::string name;
    uint32_t width  = 0;
    uint32_t height = 0;
    uint32_t format = 0;
    uint32_t pixelType = 0;
    std::vector<uint8_t> rgba;
};

struct CgfxLut {
    std::string name;
    bool isSigned = false; // +0x08: 0 -> ABS mode (0..255), 1 -> signed mode (0..127 for >=0, 128..255 for <0)
    float table[256] = {};
};

struct CgfxMaterial {
    std::string name;
    std::string texNames[3];
    std::string lutD0Name;
    std::string lutD1Name;
    hle::pica200::PicaCmdDecoder::SamplerConfig samplers[3];
    hle::pica200::PicaMaterialState picaState;
};

struct CgfxSubMesh {
    uint32_t shapeIndex    = 0;
    uint32_t materialIndex = 0;
    uint32_t indexOffset   = 0;
    uint32_t indexCount    = 0;
};

struct CgfxModel {
    std::string name;
    std::vector<CgfxVertex>   vertices;
    std::vector<uint32_t>     indices;
    std::vector<CgfxMaterial> materials;
    std::vector<CgfxSubMesh>  submeshes;
};

class CgfxFile {
private:
    std::vector<uint8_t> m_data;
    size_t m_dataBlockOffset = 0;

    uint32_t readU32(size_t off) const {
        if (off + 4 > m_data.size()) return 0;
        uint32_t v; std::memcpy(&v, m_data.data() + off, 4); return v;
    }
    int32_t readS32(size_t off) const {
        if (off + 4 > m_data.size()) return 0;
        int32_t v; std::memcpy(&v, m_data.data() + off, 4); return v;
    }
    uint16_t readU16(size_t off) const {
        if (off + 2 > m_data.size()) return 0;
        uint16_t v; std::memcpy(&v, m_data.data() + off, 2); return v;
    }
    float readFloat(size_t off) const {
        if (off + 4 > m_data.size()) return 0.0f;
        float v; std::memcpy(&v, m_data.data() + off, 4); return v;
    }
    std::string readString(size_t off) const {
        if (off >= m_data.size()) return "";
        size_t end = off;
        while (end < m_data.size() && m_data[end] != 0) ++end;
        return std::string(reinterpret_cast<const char*>(m_data.data() + off), end - off);
    }

    static void mulMat34(const float* A, const float* B, float* out) {
        float tmp[12];
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 4; ++c) {
                float s = A[r * 4 + 0] * B[0 * 4 + c]
                        + A[r * 4 + 1] * B[1 * 4 + c]
                        + A[r * 4 + 2] * B[2 * 4 + c];
                if (c == 3) s += A[r * 4 + 3];
                tmp[r * 4 + c] = s;
            }
        }
        std::memcpy(out, tmp, sizeof(tmp));
    }

    static void transformPointMat34(const float* M, float* p) {
        float x = p[0], y = p[1], z = p[2];
        p[0] = M[0] * x + M[1] * y + M[2] * z + M[3];
        p[1] = M[4] * x + M[5] * y + M[6] * z + M[7];
        p[2] = M[8] * x + M[9] * y + M[10] * z + M[11];
    }

    static void transformNormalMat34(const float* M, float* n) {
        float c00 = M[5] * M[10] - M[6] * M[9];
        float c01 = -(M[4] * M[10] - M[6] * M[8]);
        float c02 = M[4] * M[9] - M[5] * M[8];
        float c10 = -(M[1] * M[10] - M[2] * M[9]);
        float c11 = M[0] * M[10] - M[2] * M[8];
        float c12 = -(M[0] * M[9] - M[1] * M[8]);
        float c20 = M[1] * M[6] - M[2] * M[5];
        float c21 = -(M[0] * M[6] - M[2] * M[4]);
        float c22 = M[0] * M[5] - M[1] * M[4];
        float det = M[0] * c00 + M[1] * c01 + M[2] * c02;
        float invDet = (det > 1e-8f || det < -1e-8f) ? (1.0f / det) : 1.0f;
        float x = n[0], y = n[1], z = n[2];
        float rx = (c00 * x + c01 * y + c02 * z) * invDet;
        float ry = (c10 * x + c11 * y + c12 * z) * invDet;
        float rz = (c20 * x + c21 * y + c22 * z) * invDet;
        float lenSq = rx * rx + ry * ry + rz * rz;
        if (lenSq > 1e-12f) {
            float invLen = 1.0f / std::sqrt(lenSq);
            n[0] = rx * invLen; n[1] = ry * invLen; n[2] = rz * invLen;
        }
    }

public:
    std::vector<CgfxTexture> textures;
    std::vector<CgfxLut>     luts;
    std::vector<CgfxModel>   models;

    bool loadFromFile(const std::string& path) {
        std::ifstream f(path, std::ios::binary);
        if (!f.is_open()) return false;
        f.seekg(0, std::ios::end);
        size_t sz = static_cast<size_t>(f.tellg());
        f.seekg(0, std::ios::beg);
        m_data.resize(sz);
        f.read(reinterpret_cast<char*>(m_data.data()), sz);
        return parse();
    }

    bool parse() {
        textures.clear();
        luts.clear();
        models.clear();
        m_dataBlockOffset = 0;
        if (m_data.size() < 0x40 || std::memcmp(m_data.data(), "CGFX", 4) != 0) return false;
        for (size_t i = 0; i + 4 <= m_data.size(); i += 4) {
            if (std::memcmp(m_data.data() + i, "DATA", 4) == 0) {
                m_dataBlockOffset = i;
                break;
            }
        }
        if (m_dataBlockOffset == 0) return false;
        parseTextures();
        parseLuts();
        parseModels();
        return true;
    }

private:
    void parseLuts() {
        // DATA slot 2 (+0x18 count, +0x1C relPtr) -> DICT of ResLookupTableSet
        uint32_t setCount = readU32(m_dataBlockOffset + 0x18);
        int32_t  setRel   = readS32(m_dataBlockOffset + 0x1C);
        if (setCount == 0 || setRel == 0) return;

        size_t setDict = (m_dataBlockOffset + 0x1C) + setRel;
        if (setDict + 12 > m_data.size() || std::memcmp(m_data.data() + setDict, "DICT", 4) != 0) return;

        uint32_t numSets = readU32(setDict + 8);
        for (uint32_t si = 1; si <= numSets; ++si) {
            size_t snp = setDict + 12 + si * 16;
            if (snp + 16 > m_data.size()) break;
            int32_t sdRel = readS32(snp + 12);
            size_t lutSet = (snp + 12) + sdRel;
            if (lutSet + 0x20 > m_data.size()) continue;

            uint32_t lCnt = readU32(lutSet + 0x18);
            int32_t  lRel = readS32(lutSet + 0x1C);
            if (lCnt == 0 || lRel == 0) continue;

            size_t lDict = (lutSet + 0x1C) + lRel;
            if (lDict + 12 > m_data.size() || std::memcmp(m_data.data() + lDict, "DICT", 4) != 0) continue;

            uint32_t numLuts = readU32(lDict + 8);
            for (uint32_t li = 1; li <= numLuts; ++li) {
                size_t lnp = lDict + 12 + li * 16;
                if (lnp + 16 > m_data.size()) break;
                int32_t lsRel = readS32(lnp + 8);
                int32_t ldRel = readS32(lnp + 12);
                std::string lName = readString((lnp + 8) + lsRel);
                size_t lutObj = (lnp + 12) + ldRel;
                if (lutObj + 0x14 > m_data.size()) continue;

                CgfxLut lut;
                lut.name = lName;
                lut.isSigned = (m_data[lutObj + 0x08] != 0);
                uint32_t cmdLen = readU32(lutObj + 0x0C);
                int32_t  cmdRel = readS32(lutObj + 0x10);
                size_t   cmdOff = (lutObj + 0x10) + cmdRel;
                // Verified against Gfx_Pica200_UploadLutCommands (0x00498274):
                // cmdOff[0] = entry 0, cmdOff[1] = 0x0fff01c8, cmdOff[2..256] = entries 1..255
                if (cmdLen >= 257 * 4 && cmdOff + 257 * 4 <= m_data.size()) {
                    lut.table[0] = static_cast<float>(readU32(cmdOff) & 0xFFF) / 4095.0f;
                    for (int e = 1; e < 256; ++e) {
                        uint32_t w = readU32(cmdOff + (1 + e) * 4);
                        lut.table[e] = static_cast<float>(w & 0xFFF) / 4095.0f;
                    }
                    luts.push_back(std::move(lut));
                }
            }
        }
    }
    void parseTextures() {
        uint32_t texCount = readU32(m_dataBlockOffset + 0x10);
        int32_t  texRel   = readS32(m_dataBlockOffset + 0x14);
        if (texCount == 0 || texRel == 0) return;

        size_t dictOff = (m_dataBlockOffset + 0x14) + texRel;
        if (dictOff + 12 > m_data.size() || std::memcmp(m_data.data() + dictOff, "DICT", 4) != 0) return;

        uint32_t num = readU32(dictOff + 8);
        for (uint32_t i = 1; i <= num; ++i) {
            size_t np = dictOff + 12 + i * 16;
            if (np + 16 > m_data.size()) break;
            int32_t sRel = readS32(np + 8);
            int32_t dRel = readS32(np + 12);
            std::string name = readString((np + 8) + sRel);
            size_t txob = (np + 12) + dRel;
            if (txob + 0x50 > m_data.size() || std::memcmp(m_data.data() + txob + 4, "TXOB", 4) != 0) continue;

            CgfxTexture tex;
            tex.name      = name;
            tex.height    = readU32(txob + 0x18);
            tex.width     = readU32(txob + 0x1C);
            tex.format    = readU32(txob + 0x20);
            tex.pixelType = readU32(txob + 0x24);
            uint32_t dataLen = readU32(txob + 0x44);
            int32_t  payRel  = readS32(txob + 0x48);
            size_t   payAbs  = (txob + 0x48) + payRel;
            if (payAbs + dataLen <= m_data.size()) {
                tex.rgba = hle::pica200::PicaTextureDecoder::decode(
                    m_data.data() + payAbs, dataLen, tex.width, tex.height, tex.format, tex.pixelType);
                textures.push_back(std::move(tex));
            }
        }
    }

    CgfxMaterial parseMaterial(const std::string& name, size_t mtob) {
        CgfxMaterial mat;
        mat.name = name;
        if (mtob + 0x290 > m_data.size() || std::memcmp(m_data.data() + mtob + 4, "MTOB", 4) != 0) return mat;

        auto& st = mat.picaState;
        float mtobTevConst[6][4] = {};
        for (int c = 0; c < 4; ++c) {
            st.emission[c]  = readFloat(mtob + 0x24 + c * 4);
            st.ambient[c]   = readFloat(mtob + 0x34 + c * 4);
            st.diffuse[c]   = readFloat(mtob + 0x44 + c * 4);
            st.specular0[c] = readFloat(mtob + 0x54 + c * 4);
            st.specular1[c] = readFloat(mtob + 0x64 + c * 4);
        }
        for (int k = 0; k < 6; ++k) {
            for (int c = 0; c < 4; ++c) {
                mtobTevConst[k][c] = readFloat(mtob + 0x74 + k * 0x10 + c * 4);
            }
        }

        // Parse MTOB TexCoord[0..2] matrices (+0x16C + tc * 0x58)
        for (int tc = 0; tc < 3; ++tc) {
            size_t tcBase = mtob + 0x16C + tc * 0x58;
            st.texCoords[tc].sourceCoord = readU32(tcBase + 0x00);
            st.texCoords[tc].matRow0[0]  = readFloat(tcBase + 0x28);
            st.texCoords[tc].matRow0[1]  = readFloat(tcBase + 0x2C);
            st.texCoords[tc].matRow0[2]  = readFloat(tcBase + 0x34);
            st.texCoords[tc].matRow1[0]  = readFloat(tcBase + 0x38);
            st.texCoords[tc].matRow1[1]  = readFloat(tcBase + 0x3C);
            st.texCoords[tc].matRow1[2]  = readFloat(tcBase + 0x44);
        }

        // Default stage 0: Modulate PrimaryColor * Texture0
        st.stages[0].srcRgb[0] = 3; st.stages[0].srcRgb[1] = 0; st.stages[0].combineRgb = 1;
        st.stages[0].srcAlpha[0] = 3; st.stages[0].srcAlpha[1] = 0; st.stages[0].combineAlpha = 1;

        // Parse embedded PICA commands in MTOB FragOp (+0x110..+0x170)
        // Note: +0x11C is DepthTest (e.g. 0x41 = ZEnable|LESS), NOT AlphaTest!
        {
            uint32_t cullVal = readU32(mtob + 0x110) & 3;
            st.cullMode = (cullVal == 1) ? hle::pica200::CullMode::FrontCCW
                        : ((cullVal == 2) ? hle::pica200::CullMode::BackCCW : hle::pica200::CullMode::Never);

            uint32_t fragCmds[20];
            for (int w = 0; w < 20; ++w) fragCmds[w] = readU32(mtob + 0x120 + w * 4);
            hle::pica200::PicaCmdDecoder::executeStream(fragCmds, 20, st);
        }

        // Deterministic SHDR (+0x288) parsing: 6 fixed 0x1C-byte stage blocks at +0x2C + tail stream at +0xD4
        int32_t shdrRel = readS32(mtob + 0x288);
        if (shdrRel != 0) {
            size_t shdr = (mtob + 0x288) + shdrRel;
            if (shdr + 0xF4 <= m_data.size()) {
                for (int stage = 0; stage < 6; ++stage) {
                    size_t blk = shdr + 0x2C + stage * 0x1C;
                    uint32_t constIdx = readU32(blk + 0x00);
                    uint32_t cmd6[6];
                    for (int w = 0; w < 6; ++w) cmd6[w] = readU32(blk + 0x04 + w * 4);
                    const float* cc = (constIdx < 6) ? mtobTevConst[constIdx] : nullptr;
                    hle::pica200::PicaCmdDecoder::decodeTevStageFixed(stage, cmd6, cc, st);
                }
                size_t tailStart = shdr + 0xD4;
                size_t maxTailWords = std::min<size_t>(10, (m_data.size() - tailStart) / 4);
                uint32_t tailWords[10] = {};
                for (size_t w = 0; w < maxTailWords; ++w) tailWords[w] = readU32(tailStart + w * 4);
                hle::pica200::PicaCmdDecoder::executeStream(tailWords, maxTailWords, st);

                // Parse SHDR + 0x28 FragmentLightingTable (verified against Gfx_Material_UploadLightingLuts @ 0x004B06E4)
                // param_2[3] = D0 (slot 0), param_2[4] = D1 (slot 1)
                int32_t ltRel = readS32(shdr + 0x28);
                if (ltRel != 0) {
                    size_t lt = (shdr + 0x28) + ltRel;
                    auto parseLutSlot = [&](size_t slotIdx, hle::pica200::LutSlotConfig& outCfg, std::string& outName) {
                        if (lt + (slotIdx + 1) * 4 > m_data.size()) return;
                        int32_t r = readS32(lt + slotIdx * 4);
                        if (r == 0) return;
                        size_t entry = (lt + slotIdx * 4) + r;
                        if (entry + 12 > m_data.size()) return;
                        outCfg.enabled     = true;
                        outCfg.inputSelect = readU32(entry + 0) & 0xFF;
                        outCfg.scaleId     = readU32(entry + 4) & 0xFF;
                        int32_t refRel     = readS32(entry + 8);
                        if (refRel != 0) {
                            size_t ref = (entry + 8) + refRel;
                            if (ref + 12 <= m_data.size()) {
                                int32_t tblRel = readS32(ref + 8);
                                if (tblRel != 0) outName = readString((ref + 8) + tblRel);
                            }
                        }
                    };
                    parseLutSlot(3, st.lutD0, mat.lutD0Name);
                    parseLutSlot(4, st.lutD1, mat.lutD1Name);
                }
            }
        }

        // Parse 3 Texture Samplers (+0x274)
        for (int s = 0; s < 3; ++s) {
            size_t off = mtob + 0x274 + s * 4;
            int32_t sRelPtr = readS32(off);
            if (sRelPtr != 0 && off + sRelPtr + 0x30 <= m_data.size()) {
                size_t sp = off + sRelPtr;
                int32_t texObjRel = readS32(sp + 8);
                if (texObjRel != 0 && sp + 8 + texObjRel + 0x20 <= m_data.size()) {
                    size_t texObj = sp + 8 + texObjRel;
                    int32_t nameRel = readS32(texObj + 0x18);
                    if (nameRel != 0) mat.texNames[s] = readString(texObj + 0x18 + nameRel);
                }
                // Sampler PICA commands start at sp + 0x10 (up to 16 words for 0x0081..0x008A)
                uint32_t sampCmds[16] = {};
                size_t maxW = std::min<size_t>(16, (m_data.size() - (sp + 0x10)) / 4);
                for (size_t w = 0; w < maxW; ++w) sampCmds[w] = readU32(sp + 0x10 + w * 4);
                hle::pica200::PicaCmdDecoder::executeStream(sampCmds, maxW, st, &mat.samplers[s]);
            }
        }

        // Check if any TEV stage uses FragmentPrimary/FragmentSecondary
        for (int i = 0; i < 6; ++i) {
            for (int k = 0; k < 3; ++k) {
                if (st.stages[i].srcRgb[k] == 1 || st.stages[i].srcRgb[k] == 2 ||
                    st.stages[i].srcAlpha[k] == 1 || st.stages[i].srcAlpha[k] == 2) {
                    st.enableFragmentLighting = true;
                }
            }
        }

        return mat;
    }

    void parseModels() {
        uint32_t modelHdrCount = readU32(m_dataBlockOffset + 0x08);
        int32_t  modelRel      = readS32(m_dataBlockOffset + 0x0C);
        if (modelHdrCount == 0 || modelRel == 0) return;

        size_t modelDict = (m_dataBlockOffset + 0x0C) + modelRel;
        if (modelDict + 12 > m_data.size() || std::memcmp(m_data.data() + modelDict, "DICT", 4) != 0) return;

        uint32_t modelCount = readU32(modelDict + 8);
        for (uint32_t m = 1; m <= modelCount; ++m) {
            size_t np = modelDict + 12 + m * 16;
            if (np + 16 > m_data.size()) break;
            int32_t sRel = readS32(np + 8);
            int32_t dRel = readS32(np + 12);
            std::string modelName = readString((np + 8) + sRel);
            size_t cmdl = (np + 12) + dRel;
            if (cmdl + 0xD0 > m_data.size() || std::memcmp(m_data.data() + cmdl + 4, "CMDL", 4) != 0) continue;

            CgfxModel model;
            model.name = modelName;

            // 1. Materials
            uint32_t matHdrCnt = readU32(cmdl + 0xBC);
            int32_t  matDictRel = readS32(cmdl + 0xC0);
            if (matHdrCnt > 0 && matDictRel != 0) {
                size_t matDict = (cmdl + 0xC0) + matDictRel;
                if (matDict + 12 <= m_data.size() && std::memcmp(m_data.data() + matDict, "DICT", 4) == 0) {
                    uint32_t numMats = readU32(matDict + 8);
                    for (uint32_t mi = 1; mi <= numMats; ++mi) {
                        size_t mnp = matDict + 12 + mi * 16;
                        if (mnp + 16 > m_data.size()) break;
                        int32_t msRel = readS32(mnp + 8);
                        int32_t mdRel = readS32(mnp + 12);
                        std::string mName = readString((mnp + 8) + msRel);
                        model.materials.push_back(parseMaterial(mName, (mnp + 12) + mdRel));
                    }
                }
            }

            // 2. Skeleton Bones (when CMDL flags & 0x80)
            struct BoneData { int32_t parent = -1; float localM[12] = {1,0,0,0,0,1,0,0,0,0,1,0}; float worldM[12] = {1,0,0,0,0,1,0,0,0,0,1,0}; bool done = false; };
            std::vector<BoneData> bones;
            if ((readU32(cmdl) & 0x80) != 0 && cmdl + 0xE4 <= m_data.size()) {
                int32_t skelRel = readS32(cmdl + 0xE0);
                if (skelRel != 0) {
                    size_t skel = (cmdl + 0xE0) + skelRel;
                    uint32_t bCnt = readU32(skel + 0x18);
                    int32_t bDictRel = readS32(skel + 0x1C);
                    if (bCnt > 0 && bDictRel != 0) {
                        size_t bDict = (skel + 0x1C) + bDictRel;
                        if (bDict + 12 <= m_data.size() && std::memcmp(m_data.data() + bDict, "DICT", 4) == 0) {
                            uint32_t nb = readU32(bDict + 8);
                            bones.resize(nb);
                            for (uint32_t bi = 1; bi <= nb; ++bi) {
                                size_t bnp = bDict + 12 + bi * 16;
                                if (bnp + 16 > m_data.size()) break;
                                size_t bp = (bnp + 12) + readS32(bnp + 12);
                                int32_t idx = readS32(bp + 0x08);
                                int32_t pidx = readS32(bp + 0x0C);
                                if (idx >= 0 && static_cast<size_t>(idx) < bones.size()) {
                                    bones[idx].parent = pidx;
                                    for (int k = 0; k < 12; ++k) bones[idx].localM[k] = readFloat(bp + 0x44 + k * 4);
                                }
                            }
                            auto resolve = [&](auto& self, size_t idx, int depth) -> void {
                                if (idx >= bones.size() || bones[idx].done || depth > 128) return;
                                int32_t pidx = bones[idx].parent;
                                if (pidx >= 0 && static_cast<size_t>(pidx) < bones.size() && static_cast<size_t>(pidx) != idx) {
                                    self(self, static_cast<size_t>(pidx), depth + 1);
                                    mulMat34(bones[pidx].worldM, bones[idx].localM, bones[idx].worldM);
                                } else {
                                    std::memcpy(bones[idx].worldM, bones[idx].localM, sizeof(float) * 12);
                                }
                                bones[idx].done = true;
                            };
                            for (size_t bi = 0; bi < bones.size(); ++bi) resolve(resolve, bi, 0);
                        }
                    }
                }
            }

            // 3. Shapes
            uint32_t shapeCount = readU32(cmdl + 0xC4);
            int32_t  shapeRel   = readS32(cmdl + 0xC8);
            struct ShapeRes { std::vector<CgfxVertex> verts; std::vector<uint32_t> idx; };
            std::vector<ShapeRes> shapes;
            if (shapeCount > 0 && shapeRel != 0) {
                size_t shapeList = (cmdl + 0xC8) + shapeRel;
                for (uint32_t si = 0; si < shapeCount; ++si) {
                    ShapeRes sr;
                    int32_t sRelPtr = readS32(shapeList + si * 4);
                    size_t sobj = (shapeList + si * 4) + sRelPtr;
                    if (sobj + 0x68 > m_data.size()) { shapes.push_back(std::move(sr)); continue; }

                    float posOffset[3] = {
                        readFloat(sobj + 0x20),
                        readFloat(sobj + 0x24),
                        readFloat(sobj + 0x28)
                    };

                    uint32_t subMeshCnt = readU32(sobj + 0x2C);
                    int32_t  subMeshRel = readS32(sobj + 0x30);
                    uint32_t vtxBufCnt  = readU32(sobj + 0x38);
                    int32_t  vtxBufRel  = readS32(sobj + 0x3C);

                    std::vector<uint8_t> vertBoneIdx;
                    bool hasBoneIdxAttr = false;

                    if (vtxBufCnt > 0 && vtxBufRel != 0) {
                        size_t vbList = (sobj + 0x3C) + vtxBufRel;
                        for (uint32_t vbi = 0; vbi < vtxBufCnt; ++vbi) {
                            size_t vbPtr = (vbList + vbi * 4) + readS32(vbList + vbi * 4);
                            if (vbPtr + 0x30 > m_data.size()) continue;
                            uint32_t vbMagic = readU32(vbPtr);
                            if (vbMagic == 0x40000002) {
                                uint32_t rawLen  = readU32(vbPtr + 0x14);
                                int32_t  rawRel  = readS32(vbPtr + 0x18);
                                uint32_t stride  = readU32(vbPtr + 0x24);
                                uint32_t attrCnt = readU32(vbPtr + 0x28);
                                int32_t  attrRel = readS32(vbPtr + 0x2C);
                                size_t rawAbs = (vbPtr + 0x18) + rawRel;

                                if (stride > 0 && rawLen >= stride && rawAbs + rawLen <= m_data.size()) {
                                    uint32_t numVerts = rawLen / stride;
                                    if (sr.verts.size() < numVerts) {
                                        sr.verts.resize(numVerts);
                                        vertBoneIdx.assign(numVerts, 0);
                                    }
                                    struct Attr { uint32_t name, fmt, elems, off; float scale; };
                                    std::vector<Attr> attrs;
                                    uint32_t curOff = 0;
                                    size_t attrList = (vbPtr + 0x2C) + attrRel;
                                    for (uint32_t a = 0; a < attrCnt; ++a) {
                                        size_t ap = (attrList + a * 4) + readS32(attrList + a * 4);
                                        Attr ai;
                                        ai.name  = readU32(ap + 0x04);
                                        ai.fmt   = readU32(ap + 0x24);
                                        ai.elems = readU32(ap + 0x28);
                                        ai.scale = readFloat(ap + 0x2C);
                                        uint32_t explicitOff = readU32(ap + 0x30);
                                        ai.off   = (explicitOff < stride) ? explicitOff : curOff;
                                        uint32_t es = (ai.fmt == 0x1406) ? 4 : ((ai.fmt == 0x1402 || ai.fmt == 0x1403) ? 2 : 1);
                                        curOff += ai.elems * es;
                                        attrs.push_back(ai);
                                    }

                                    const uint8_t* pRaw = m_data.data() + rawAbs;
                                    for (uint32_t vi = 0; vi < numVerts; ++vi) {
                                        const uint8_t* vb = pRaw + vi * stride;
                                        CgfxVertex& v = sr.verts[vi];
                                        for (const auto& ai : attrs) {
                                            const uint8_t* eb = vb + ai.off;
                                            auto readVec = [&](float* out, int maxC, float defScale) {
                                                float sc = (ai.scale != 0.0f) ? ai.scale : defScale;
                                                for (int c = 0; c < maxC && static_cast<uint32_t>(c) < ai.elems; ++c) {
                                                    if (ai.fmt == 0x1406) { std::memcpy(&out[c], eb + c * 4, 4); }
                                                    else if (ai.fmt == 0x1402) { int16_t sv; std::memcpy(&sv, eb + c * 2, 2); out[c] = sv * sc; }
                                                    else if (ai.fmt == 0x1403) { uint16_t uv; std::memcpy(&uv, eb + c * 2, 2); out[c] = uv * sc; }
                                                    else if (ai.fmt == 0x1400) { out[c] = static_cast<int8_t>(eb[c]) * sc; }
                                                    else if (ai.fmt == 0x1401) { out[c] = static_cast<uint8_t>(eb[c]) * sc; }
                                                }
                                            };
                                            if (ai.name == 0) readVec(v.pos, 3, 1.0f);
                                            else if (ai.name == 1) readVec(v.norm, 3, 1.0f / 127.0f);
                                            else if (ai.name == 3) readVec(v.color, 4, 1.0f / 255.0f);
                                            else if (ai.name == 4) readVec(v.uv0, 2, 1.0f / 32767.0f);
                                            else if (ai.name == 5) readVec(v.uv1, 2, 1.0f / 32767.0f);
                                            else if (ai.name == 7 && ai.elems >= 1) { hasBoneIdxAttr = true; vertBoneIdx[vi] = eb[0]; }
                                        }
                                    }
                                }
                            } else if (vbMagic == 0x80000000 && !sr.verts.empty()) {
                                uint32_t attrName = readU32(vbPtr + 0x04);
                                uint32_t attrFmt  = readU32(vbPtr + 0x0C);
                                uint32_t attrEl   = readU32(vbPtr + 0x10);
                                if (attrFmt == 0x1406) {
                                    if (attrName == 1 && attrEl >= 3) {
                                        float nx = readFloat(vbPtr + 0x20), ny = readFloat(vbPtr + 0x24), nz = readFloat(vbPtr + 0x28);
                                        for (auto& v : sr.verts) { v.norm[0] = nx; v.norm[1] = ny; v.norm[2] = nz; }
                                    } else if (attrName == 3 && attrEl >= 4) {
                                        float r = readFloat(vbPtr + 0x20), g = readFloat(vbPtr + 0x24),
                                              b = readFloat(vbPtr + 0x28), a = readFloat(vbPtr + 0x2C);
                                        for (auto& v : sr.verts) { v.color[0] = r; v.color[1] = g; v.color[2] = b; v.color[3] = a; }
                                    } else if (attrName == 4 && attrEl >= 2) {
                                        float fu = readFloat(vbPtr + 0x20), fv = readFloat(vbPtr + 0x24);
                                        for (auto& v : sr.verts) { v.uv0[0] = fu; v.uv0[1] = fv; }
                                    }
                                }
                            }
                        }
                    }

                    for (auto& v : sr.verts) {
                        v.pos[0] += posOffset[0];
                        v.pos[1] += posOffset[1];
                        v.pos[2] += posOffset[2];
                    }

                    std::vector<bool> vertSkinned(sr.verts.size(), false);
                    if (subMeshCnt > 0 && subMeshRel != 0) {
                        size_t smList = (sobj + 0x30) + subMeshRel;
                        for (uint32_t smi = 0; smi < subMeshCnt; ++smi) {
                            size_t smPtr = (smList + smi * 4) + readS32(smList + smi * 4);
                            if (smPtr + 0x14 > m_data.size()) continue;

                            std::vector<uint32_t> relatedBones;
                            uint32_t rbCnt = readU32(smPtr + 0x00);
                            int32_t  rbRel = readS32(smPtr + 0x04);
                            if (rbCnt > 0 && rbRel != 0) {
                                size_t rbList = (smPtr + 0x04) + rbRel;
                                for (uint32_t bi = 0; bi < rbCnt; ++bi) relatedBones.push_back(readU32(rbList + bi * 4));
                            }

                            std::vector<uint32_t> smIdx;
                            uint32_t skinMode = readU32(smPtr + 0x08);
                            uint32_t faceCnt = readU32(smPtr + 0x0C);
                            int32_t  faceRel = readS32(smPtr + 0x10);
                            if (faceCnt > 0 && faceRel != 0) {
                                size_t faceList = (smPtr + 0x10) + faceRel;
                                for (uint32_t fi = 0; fi < faceCnt; ++fi) {
                                    size_t facePtr = (faceList + fi * 4) + readS32(faceList + fi * 4);
                                    uint32_t fdCnt = readU32(facePtr + 0x00);
                                    int32_t  fdRel = readS32(facePtr + 0x04);
                                    if (fdCnt > 0 && fdRel != 0) {
                                        size_t fdList = (facePtr + 0x04) + fdRel;
                                        for (uint32_t fdi = 0; fdi < fdCnt; ++fdi) {
                                            size_t fdPtr = (fdList + fdi * 4) + readS32(fdList + fdi * 4);
                                            uint32_t idxFmt = readU32(fdPtr + 0x00);
                                            uint32_t bufLen = readU32(fdPtr + 0x08);
                                            int32_t  bufRel = readS32(fdPtr + 0x0C);
                                            size_t bufAbs = (fdPtr + 0x0C) + bufRel;
                                            if (bufAbs + bufLen <= m_data.size()) {
                                                if (idxFmt == 0x1403) {
                                                    for (uint32_t k = 0; k + 1 < bufLen; k += 2) smIdx.push_back(readU16(bufAbs + k));
                                                } else if (idxFmt == 0x1401) {
                                                    for (uint32_t k = 0; k < bufLen; ++k) smIdx.push_back(m_data[bufAbs + k]);
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            // Only apply bone transform when skinMode != 2 (Gfx_ResShape_EmitBoneMatrices @ 0x0048D03C)
                            if (skinMode != 2 && !bones.empty() && !relatedBones.empty()) {
                                for (uint32_t idx : smIdx) {
                                    if (idx >= sr.verts.size() || vertSkinned[idx]) continue;
                                    uint32_t tb = relatedBones[0];
                                    if (hasBoneIdxAttr && vertBoneIdx[idx] < relatedBones.size()) tb = relatedBones[vertBoneIdx[idx]];
                                    if (tb < bones.size()) {
                                        transformPointMat34(bones[tb].worldM, sr.verts[idx].pos);
                                        transformNormalMat34(bones[tb].worldM, sr.verts[idx].norm);
                                        vertSkinned[idx] = true;
                                    }
                                }
                            }
                            sr.idx.insert(sr.idx.end(), smIdx.begin(), smIdx.end());
                        }
                    }
                    shapes.push_back(std::move(sr));
                }
            }

            // 4. Meshes -> Submeshes
            uint32_t meshCount = readU32(cmdl + 0xB4);
            int32_t  meshRel   = readS32(cmdl + 0xB8);
            if (meshCount > 0 && meshRel != 0) {
                size_t meshList = (cmdl + 0xB8) + meshRel;
                for (uint32_t mi = 0; mi < meshCount; ++mi) {
                    size_t mPtr = (meshList + mi * 4) + readS32(meshList + mi * 4);
                    uint32_t sIdx = readU32(mPtr + 0x18);
                    uint32_t matIdx = readU32(mPtr + 0x1C);
                    if (sIdx < shapes.size() && !shapes[sIdx].idx.empty()) {
                        uint32_t baseV = static_cast<uint32_t>(model.vertices.size());
                        uint32_t baseI = static_cast<uint32_t>(model.indices.size());
                        model.vertices.insert(model.vertices.end(), shapes[sIdx].verts.begin(), shapes[sIdx].verts.end());
                        for (uint32_t idx : shapes[sIdx].idx) model.indices.push_back(baseV + idx);
                        model.submeshes.push_back({sIdx, matIdx, baseI, static_cast<uint32_t>(shapes[sIdx].idx.size())});
                    }
                }
            }
            models.push_back(std::move(model));
        }
    }
};

} // namespace acnl::nw::cgfx
