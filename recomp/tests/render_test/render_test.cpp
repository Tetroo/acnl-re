#include "../../hle_3ds/pica200/GlContextWin32.hpp"
#include "../../hle_3ds/pica200/PicaTevShader.hpp"
#include "../../nw/cgfx/CgfxFile.hpp"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

using namespace acnl::hle::pica200;
using namespace acnl::nw::cgfx;

struct Mat4 {
    float m[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    static Mat4 mul(const Mat4& a, const Mat4& b) {
        Mat4 r{};
        for (int c = 0; c < 4; ++c)
            for (int row = 0; row < 4; ++row) {
                r.m[c * 4 + row] = a.m[0 * 4 + row] * b.m[c * 4 + 0]
                                 + a.m[1 * 4 + row] * b.m[c * 4 + 1]
                                 + a.m[2 * 4 + row] * b.m[c * 4 + 2]
                                 + a.m[3 * 4 + row] * b.m[c * 4 + 3];
            }
        return r;
    }
    static Mat4 perspective(float fovDeg, float aspect, float zn, float zf) {
        float f = 1.0f / std::tan(fovDeg * 3.14159265f / 360.0f);
        Mat4 r{}; std::memset(r.m, 0, sizeof(r.m));
        r.m[0] = f / aspect; r.m[5] = f;
        r.m[10] = (zf + zn) / (zn - zf); r.m[11] = -1.0f;
        r.m[14] = (2.0f * zf * zn) / (zn - zf);
        return r;
    }
    static Mat4 lookAt(const float eye[3], const float center[3], const float up[3]) {
        float fx = center[0] - eye[0], fy = center[1] - eye[1], fz = center[2] - eye[2];
        float fl = std::sqrt(fx*fx + fy*fy + fz*fz); fx /= fl; fy /= fl; fz /= fl;
        float sx = fy * up[2] - fz * up[1], sy = fz * up[0] - fx * up[2], sz = fx * up[1] - fy * up[0];
        float sl = std::sqrt(sx*sx + sy*sy + sz*sz); sx /= sl; sy /= sl; sz /= sl;
        float ux = sy * fz - sz * fy, uy = sz * fx - sx * fz, uz = sx * fy - sy * fx;
        Mat4 r{};
        r.m[0] = sx;  r.m[4] = sy;  r.m[8]  = sz;  r.m[12] = -(sx*eye[0] + sy*eye[1] + sz*eye[2]);
        r.m[1] = ux;  r.m[5] = uy;  r.m[9]  = uz;  r.m[13] = -(ux*eye[0] + uy*eye[1] + uz*eye[2]);
        r.m[2] = -fx; r.m[6] = -fy; r.m[10] = -fz; r.m[14] =  (fx*eye[0] + fy*eye[1] + fz*eye[2]);
        r.m[3] = 0;   r.m[7] = 0;   r.m[11] = 0;   r.m[15] = 1.0f;
        return r;
    }
    static Mat4 translate(float x, float y, float z) {
        Mat4 r{}; r.m[12] = x; r.m[13] = y; r.m[14] = z; return r;
    }
    static Mat4 scale(float s) {
        Mat4 r{}; r.m[0] = s; r.m[5] = s; r.m[10] = s; return r;
    }
};

struct GpuMesh {
    GLuint vao = 0, vbo = 0, ebo = 0;
    CgfxModel model;
};

static GLenum toGlWrap(TextureWrap w) {
    switch (w) {
        case TextureWrap::ClampToEdge:
        case TextureWrap::ClampToBorder: return GL_CLAMP_TO_EDGE;
        case TextureWrap::Repeat:        return GL_REPEAT;
        case TextureWrap::MirroredRepeat:return GL_MIRRORED_REPEAT;
    }
    return GL_REPEAT;
}

static GLuint compileProgram(GlHost& gl) {
    auto compile = [&](GLenum type, const char* src) -> GLuint {
        GLuint s = gl.glCreateShader(type);
        gl.glShaderSource(s, 1, &src, nullptr);
        gl.glCompileShader(s);
        GLint ok = 0; gl.glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[1024]; gl.glGetShaderInfoLog(s, sizeof(log), nullptr, log);
            std::printf("Shader error: %s\n", log);
        }
        return s;
    };
    GLuint vs = compile(GL_VERTEX_SHADER, PICA200_VERTEX_SHADER_GLSL);
    GLuint fs = compile(GL_FRAGMENT_SHADER, PICA200_FRAGMENT_SHADER_GLSL);
    GLuint prog = gl.glCreateProgram();
    gl.glAttachShader(prog, vs);
    gl.glAttachShader(prog, fs);
    gl.glLinkProgram(prog);
    GLint ok = 0; gl.glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024]; gl.glGetProgramInfoLog(prog, sizeof(log), nullptr, log);
        std::printf("Link error: %s\n", log);
    }
    return prog;
}

struct GpuLut {
    GLuint texId = 0;
    bool isSigned = false;
};

static float picaLutScale(uint32_t scaleId) {
    switch (scaleId & 7) {
        case 0: return 1.0f;
        case 1: return 2.0f;
        case 2: return 4.0f;
        case 3: return 8.0f;
        case 6: return 0.25f;
        case 7: return 0.5f;
        default: return 1.0f;
    }
}

#ifndef GL_R32F
#define GL_R32F 0x822E
#endif

static GpuLut uploadLut(const CgfxLut& lut) {
    GpuLut glLut;
    glLut.isSigned = lut.isSigned;
    glGenTextures(1, &glLut.texId);
    glBindTexture(GL_TEXTURE_2D, glLut.texId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, 256, 1, 0, GL_RED, GL_FLOAT, lut.table);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return glLut;
}

static GLuint uploadTexture(const CgfxTexture& t) {
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    std::vector<uint8_t> flipped(t.rgba.size());
    size_t rowBytes = static_cast<size_t>(t.width) * 4;
    for (uint32_t y = 0; y < t.height; ++y) {
        std::memcpy(flipped.data() + static_cast<size_t>(t.height - 1 - y) * rowBytes,
                    t.rgba.data() + static_cast<size_t>(y) * rowBytes,
                    rowBytes);
    }
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, t.width, t.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, flipped.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return id;
}

static GpuMesh uploadModel(GlHost& gl, const CgfxModel& m) {
    GpuMesh gm;
    gm.model = m;
    float minV[3] = {1e9f, 1e9f, 1e9f}, maxV[3] = {-1e9f, -1e9f, -1e9f};
    for (const auto& v : m.vertices) {
        for (int i = 0; i < 3; ++i) {
            if (v.pos[i] < minV[i]) minV[i] = v.pos[i];
            if (v.pos[i] > maxV[i]) maxV[i] = v.pos[i];
        }
    }
    std::printf("  Model %s: verts=%zu, idx=%zu, sub=%zu, mats=%zu, bbox=[%.1f..%.1f, %.1f..%.1f, %.1f..%.1f]\n",
        m.name.c_str(), m.vertices.size(), m.indices.size(), m.submeshes.size(), m.materials.size(),
        minV[0], maxV[0], minV[1], maxV[1], minV[2], maxV[2]);
    gl.glGenVertexArrays(1, &gm.vao);
    gl.glGenBuffers(1, &gm.vbo);
    gl.glGenBuffers(1, &gm.ebo);
    gl.glBindVertexArray(gm.vao);
    gl.glBindBuffer(GL_ARRAY_BUFFER, gm.vbo);
    gl.glBufferData(GL_ARRAY_BUFFER, m.vertices.size() * sizeof(CgfxVertex), m.vertices.data(), GL_STATIC_DRAW);
    gl.glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gm.ebo);
    gl.glBufferData(GL_ELEMENT_ARRAY_BUFFER, m.indices.size() * sizeof(uint32_t), m.indices.data(), GL_STATIC_DRAW);

    gl.glEnableVertexAttribArray(0); gl.glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(CgfxVertex), (void*)offsetof(CgfxVertex, pos));
    gl.glEnableVertexAttribArray(1); gl.glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(CgfxVertex), (void*)offsetof(CgfxVertex, norm));
    gl.glEnableVertexAttribArray(2); gl.glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(CgfxVertex), (void*)offsetof(CgfxVertex, color));
    gl.glEnableVertexAttribArray(3); gl.glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(CgfxVertex), (void*)offsetof(CgfxVertex, uv0));
    gl.glEnableVertexAttribArray(4); gl.glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, sizeof(CgfxVertex), (void*)offsetof(CgfxVertex, uv1));
    return gm;
}

static void drawModel(GlHost& gl, GLuint prog, const GpuMesh& gm, const Mat4& modelMat, const Mat4& vp,
                      const float camPos[3], const std::unordered_map<std::string, GLuint>& texMap,
                      const std::unordered_map<std::string, GpuLut>& lutMap) {
    Mat4 mvp = Mat4::mul(vp, modelMat);
    float normMat[9] = {
        modelMat.m[0], modelMat.m[1], modelMat.m[2],
        modelMat.m[4], modelMat.m[5], modelMat.m[6],
        modelMat.m[8], modelMat.m[9], modelMat.m[10]
    };
    gl.glUniformMatrix4fv(gl.glGetUniformLocation(prog, "u_MVP"), 1, GL_FALSE, mvp.m);
    gl.glUniformMatrix4fv(gl.glGetUniformLocation(prog, "u_Model"), 1, GL_FALSE, modelMat.m);
    gl.glUniformMatrix3fv(gl.glGetUniformLocation(prog, "u_NormalMat"), 1, GL_FALSE, normMat);
    gl.glUniform3f(gl.glGetUniformLocation(prog, "u_CameraPos"), camPos[0], camPos[1], camPos[2]);
    gl.glUniform3f(gl.glGetUniformLocation(prog, "u_LightDir"), 0.35f, 0.80f, 0.55f);
    gl.glUniform3f(gl.glGetUniformLocation(prog, "u_LightDiffuse"), 0.65f, 0.65f, 0.62f);
    gl.glUniform3f(gl.glGetUniformLocation(prog, "u_LightAmbient"), 0.48f, 0.48f, 0.50f);
    gl.glUniform3f(gl.glGetUniformLocation(prog, "u_LightSpecular0"), 0.22f, 0.22f, 0.25f);
    gl.glUniform3f(gl.glGetUniformLocation(prog, "u_LightSpecular1"), 0.16f, 0.16f, 0.14f);

    gl.glBindVertexArray(gm.vao);
    for (const auto& sm : gm.model.submeshes) {
        const CgfxMaterial* mat = (sm.materialIndex < gm.model.materials.size())
                                ? &gm.model.materials[sm.materialIndex] : nullptr;
        PicaMaterialState defaultSt;
        defaultSt.stages[0].srcRgb[0] = 3; defaultSt.stages[0].srcRgb[1] = 0; defaultSt.stages[0].combineRgb = 1;
        defaultSt.stages[0].srcAlpha[0] = 3; defaultSt.stages[0].srcAlpha[1] = 0; defaultSt.stages[0].combineAlpha = 1;
        const PicaMaterialState& st = mat ? mat->picaState : defaultSt;

        // Culling
        if (st.cullMode == CullMode::Never) {
            glDisable(GL_CULL_FACE);
        } else {
            glEnable(GL_CULL_FACE);
            glCullFace(st.cullMode == CullMode::FrontCCW ? GL_FRONT : GL_BACK);
        }

        // Blending
        if (st.blendEnable) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        } else {
            glDisable(GL_BLEND);
        }

        // Bind up to 3 texture slots with native Sampler Wrap/Filter
        const char* uHas[3] = { "u_HasTex0", "u_HasTex1", "u_HasTex2" };
        const char* uSam[3] = { "u_Tex0", "u_Tex1", "u_Tex2" };
        for (int s = 0; s < 3; ++s) {
            gl.glActiveTexture(GL_TEXTURE0 + s);
            bool bound = false;
            if (mat && !mat->texNames[s].empty()) {
                auto it = texMap.find(mat->texNames[s]);
                if (it != texMap.end()) {
                    glBindTexture(GL_TEXTURE_2D, it->second);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, toGlWrap(mat->samplers[s].wrapS));
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, toGlWrap(mat->samplers[s].wrapT));
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mat->samplers[s].minLinear ? GL_LINEAR : GL_NEAREST);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mat->samplers[s].magLinear ? GL_LINEAR : GL_NEAREST);
                    bound = true;
                }
            }
            gl.glUniform1i(gl.glGetUniformLocation(prog, uHas[s]), bound ? 1 : 0);
            gl.glUniform1i(gl.glGetUniformLocation(prog, uSam[s]), s);
        }
        if (mat) {
            std::printf("    Submesh mat=%s tex0=%s (found=%d, wrap=%u/%u) alpha=%d(f=%d,ref=%.2f) c0=(%.2f,%.2f,%.2f,%.2f) s0=[src:%u,%u,%u comb:%u] s1=[src:%u,%u,%u comb:%u] frag=%d\n",
                mat->name.c_str(), mat->texNames[0].c_str(),
                (!mat->texNames[0].empty() && texMap.count(mat->texNames[0])) ? 1 : 0,
                static_cast<uint32_t>(mat->samplers[0].wrapS),
                static_cast<uint32_t>(mat->samplers[0].wrapT),
                st.alphaTestEnable ? 1 : 0,
                static_cast<int>(st.alphaTestFunc),
                st.alphaTestRef,
                st.stages[0].constColor[0], st.stages[0].constColor[1], st.stages[0].constColor[2], st.stages[0].constColor[3],
                st.stages[0].srcRgb[0], st.stages[0].srcRgb[1], st.stages[0].srcRgb[2], st.stages[0].combineRgb,
                st.stages[1].srcRgb[0], st.stages[1].srcRgb[1], st.stages[1].srcRgb[2], st.stages[1].combineRgb,
                st.enableFragmentLighting ? 1 : 0);
        }

        for (int tc = 0; tc < 3; ++tc) {
            std::string idx = "[" + std::to_string(tc) + "]";
            gl.glUniform1i(gl.glGetUniformLocation(prog, ("u_TexCoordSrc" + idx).c_str()), static_cast<int>(st.texCoords[tc].sourceCoord));
            gl.glUniform3f(gl.glGetUniformLocation(prog, ("u_TexCoordRow0" + idx).c_str()),
                           st.texCoords[tc].matRow0[0], st.texCoords[tc].matRow0[1], st.texCoords[tc].matRow0[2]);
            gl.glUniform3f(gl.glGetUniformLocation(prog, ("u_TexCoordRow1" + idx).c_str()),
                           st.texCoords[tc].matRow1[0], st.texCoords[tc].matRow1[1], st.texCoords[tc].matRow1[2]);
        }

        // Bind native PICA200 D0 (slot 3) and D1 (slot 4) LUTs
        auto bindLut = [&](int texUnit, const LutSlotConfig& cfg, const std::string& name,
                           const char* uTex, const char* uHas, const char* uInp, const char* uScl, const char* uSgn) {
            bool ok = false;
            int isSgn = 0;
            if (cfg.enabled && !name.empty()) {
                auto it = lutMap.find(name);
                if (it != lutMap.end()) {
                    gl.glActiveTexture(GL_TEXTURE0 + texUnit);
                    glBindTexture(GL_TEXTURE_2D, it->second.texId);
                    isSgn = it->second.isSigned ? 1 : 0;
                    ok = true;
                }
            }
            gl.glUniform1i(gl.glGetUniformLocation(prog, uTex), texUnit);
            gl.glUniform1i(gl.glGetUniformLocation(prog, uHas), ok ? 1 : 0);
            gl.glUniform1i(gl.glGetUniformLocation(prog, uInp), static_cast<int>(cfg.inputSelect));
            gl.glUniform1f(gl.glGetUniformLocation(prog, uScl), picaLutScale(cfg.scaleId));
            gl.glUniform1i(gl.glGetUniformLocation(prog, uSgn), isSgn);
        };
        bindLut(3, st.lutD0, mat ? mat->lutD0Name : "", "u_LutD0", "u_HasLutD0", "u_LutD0Input", "u_LutD0Scale", "u_LutD0Signed");
        bindLut(4, st.lutD1, mat ? mat->lutD1Name : "", "u_LutD1", "u_HasLutD1", "u_LutD1Input", "u_LutD1Scale", "u_LutD1Signed");

        gl.glUniform1i(gl.glGetUniformLocation(prog, "u_EnableFragLighting"), st.enableFragmentLighting ? 1 : 0);
        gl.glUniform4f(gl.glGetUniformLocation(prog, "u_MatEmission"), st.emission[0], st.emission[1], st.emission[2], st.emission[3]);
        gl.glUniform4f(gl.glGetUniformLocation(prog, "u_MatAmbient"), st.ambient[0], st.ambient[1], st.ambient[2], st.ambient[3]);
        gl.glUniform4f(gl.glGetUniformLocation(prog, "u_MatDiffuse"), st.diffuse[0], st.diffuse[1], st.diffuse[2], st.diffuse[3]);
        gl.glUniform4f(gl.glGetUniformLocation(prog, "u_MatSpecular0"), st.specular0[0], st.specular0[1], st.specular0[2], st.specular0[3]);
        gl.glUniform4f(gl.glGetUniformLocation(prog, "u_MatSpecular1"), st.specular1[0], st.specular1[1], st.specular1[2], st.specular1[3]);

        gl.glUniform4f(gl.glGetUniformLocation(prog, "u_TevBufferColor"),
                       st.texEnvBufferColor[0], st.texEnvBufferColor[1], st.texEnvBufferColor[2], st.texEnvBufferColor[3]);

        for (int i = 0; i < 6; ++i) {
            const auto& ts = st.stages[i];
            std::string idx = "[" + std::to_string(i) + "]";
            gl.glUniform4i(gl.glGetUniformLocation(prog, ("u_TevRgbA" + idx).c_str()), ts.srcRgb[0], ts.srcRgb[1], ts.srcRgb[2], ts.combineRgb);
            gl.glUniform4i(gl.glGetUniformLocation(prog, ("u_TevRgbB" + idx).c_str()), ts.opRgb[0], ts.opRgb[1], ts.opRgb[2], ts.scaleRgb);
            gl.glUniform4i(gl.glGetUniformLocation(prog, ("u_TevAlphaA" + idx).c_str()), ts.srcAlpha[0], ts.srcAlpha[1], ts.srcAlpha[2], ts.combineAlpha);
            gl.glUniform4i(gl.glGetUniformLocation(prog, ("u_TevAlphaB" + idx).c_str()), ts.opAlpha[0], ts.opAlpha[1], ts.opAlpha[2], ts.scaleAlpha);
            gl.glUniform4f(gl.glGetUniformLocation(prog, ("u_TevConstColor" + idx).c_str()), ts.constColor[0], ts.constColor[1], ts.constColor[2], ts.constColor[3]);
            gl.glUniform2i(gl.glGetUniformLocation(prog, ("u_TevWriteBuffer" + idx).c_str()), ts.writeBufferRgb ? 1 : 0, ts.writeBufferAlpha ? 1 : 0);
        }

        gl.glUniform1i(gl.glGetUniformLocation(prog, "u_AlphaTestEnable"), st.alphaTestEnable ? 1 : 0);
        gl.glUniform1i(gl.glGetUniformLocation(prog, "u_AlphaTestFunc"), static_cast<int>(st.alphaTestFunc));
        gl.glUniform1f(gl.glGetUniformLocation(prog, "u_AlphaTestRef"), st.alphaTestRef);

        glDrawElements(GL_TRIANGLES, sm.indexCount, GL_UNSIGNED_INT, (void*)(uintptr_t)(sm.indexOffset * sizeof(uint32_t)));
    }
}

static void saveFboPng(const char* outPath, int w, int h) {
    std::vector<uint8_t> pixels(w * h * 4);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    stbi_flip_vertically_on_write(1);
    stbi_write_png(outPath, w, h, 4, pixels.data(), w * 4);
    std::printf("[+] Saved %s\n", outPath);
}

int main() {
    GlHost gl;
    if (!gl.initHidden()) {
        std::printf("[-] Failed to create hidden OpenGL 3.3 context\n");
        return 1;
    }

    const int W = 800, H = 600;
    GLuint fbo = 0, colorTex = 0, depthRb = 0;
    gl.glGenFramebuffers(1, &fbo);
    gl.glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glGenTextures(1, &colorTex);
    glBindTexture(GL_TEXTURE_2D, colorTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, W, H, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    gl.glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colorTex, 0);
    gl.glGenRenderbuffers(1, &depthRb);
    gl.glBindRenderbuffer(GL_RENDERBUFFER, depthRb);
    gl.glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, W, H);
    gl.glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRb);
    if (gl.glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::printf("[-] FBO incomplete\n");
        return 1;
    }

    GLuint prog = compileProgram(gl);
    gl.glUseProgram(prog);
    glViewport(0, 0, W, H);
    glEnable(GL_DEPTH_TEST);

    const std::string romfs = "tools/work/romfs_out/";
    auto loadIntoMap = [&](const std::string& relPath,
                           std::unordered_map<std::string, GLuint>& texMap,
                           std::unordered_map<std::string, GpuLut>& lutMap) -> CgfxFile {
        CgfxFile f;
        if (!f.loadFromFile(romfs + relPath)) {
            std::printf("[-] Failed to load %s\n", relPath.c_str());
            return f;
        }
        std::printf("[*] Loaded %s: %zu textures, %zu luts, %zu models\n",
                    relPath.c_str(), f.textures.size(), f.luts.size(), f.models.size());
        for (const auto& t : f.textures) {
            texMap[t.name] = uploadTexture(t);
        }
        for (const auto& l : f.luts) {
            lutMap[l.name] = uploadLut(l);
        }
        return f;
    };

    // 1. Render Items (FgItemOutside.bcres — 8 iconic items + FgLut.bcres)
    {
        std::unordered_map<std::string, GLuint> texMap;
        std::unordered_map<std::string, GpuLut> lutMap;
        loadIntoMap("Fg/Bcres/FgLut.bcres", texMap, lutMap);
        CgfxFile items = loadIntoMap("Fg/Bcres/FgItemOutside.bcres", texMap, lutMap);
        glClearColor(0.35f, 0.55f, 0.35f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        float eye[3] = { 0.0f, 42.0f, 88.0f }, center[3] = { 0.0f, 6.0f, 0.0f }, up[3] = { 0, 1, 0 };
        Mat4 vp = Mat4::mul(Mat4::perspective(45.0f, float(W)/H, 1.0f, 1000.0f), Mat4::lookAt(eye, center, up));
        const int iconicIdx[8] = { 4, 87, 94, 76, 65, 49, 137, 7 };
        for (int i = 0; i < 8; ++i) {
            int mi = iconicIdx[i];
            if (mi >= static_cast<int>(items.models.size())) continue;
            GpuMesh gm = uploadModel(gl, items.models[mi]);
            float x = (i % 4 - 1.5f) * 26.0f;
            float z = (i / 4 - 0.5f) * 28.0f;
            drawModel(gl, prog, gm, Mat4::translate(x, 0.0f, z), vp, eye, texMap, lutMap);
        }
        saveFboPng("recomp/build/out_items.png", W, H);
    }

    // 2. Render Building (Town Hall sobj_officeA00 + Lut_sobj.bcres)
    {
        std::unordered_map<std::string, GLuint> texMap;
        std::unordered_map<std::string, GpuLut> lutMap;
        loadIntoMap("Strc/sobj/lut/Lut_sobj.bcres", texMap, lutMap);
        CgfxFile bld = loadIntoMap("Strc/sobj/sobj_officeA00/sobj_officeA00.bcres", texMap, lutMap);
        loadIntoMap("Strc/sobj/sobj_officeA00/Textures/season00/season00.bcres", texMap, lutMap);
        glClearColor(0.45f, 0.72f, 0.92f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        float eye[3] = { 60.0f, 105.0f, 250.0f }, center[3] = { 0.0f, 48.0f, 0.0f }, up[3] = { 0, 1, 0 };
        Mat4 vp = Mat4::mul(Mat4::perspective(45.0f, float(W)/H, 1.0f, 2000.0f), Mat4::lookAt(eye, center, up));
        for (const auto& m : bld.models) {
            GpuMesh gm = uploadModel(gl, m);
            drawModel(gl, prog, gm, Mat4::translate(0.0f, 0.0f, 0.0f), vp, eye, texMap, lutMap);
        }
        saveFboPng("recomp/build/out_building.png", W, H);
    }

    // 3. Render 2 Villagers / NPCs (szo + ant00) with shared CMN.bcres (flocky + Lut_npc) + clothes
    {
        std::unordered_map<std::string, GLuint> texMap1, texMap2;
        std::unordered_map<std::string, GpuLut> lutMap;
        loadIntoMap("Npc/Normal/CMN.bcres", texMap1, lutMap);
        loadIntoMap("Npc/Normal/CMN.bcres", texMap2, lutMap);
        CgfxFile npc1 = loadIntoMap("Npc/Special/Model/szo.bcres", texMap1, lutMap);
        CgfxFile npc2 = loadIntoMap("Npc/Normal/Model/ant00.bcres", texMap2, lutMap);
        loadIntoMap("Item/Model/tops_aloha_red.bcres", texMap2, lutMap);
        glClearColor(0.32f, 0.52f, 0.34f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        float eye[3] = { 0.0f, 32.0f, 84.0f }, center[3] = { 0.0f, 22.0f, 0.0f }, up[3] = { 0, 1, 0 };
        Mat4 vp = Mat4::mul(Mat4::perspective(42.0f, float(W)/H, 1.0f, 1000.0f), Mat4::lookAt(eye, center, up));
        if (!npc1.models.empty()) {
            GpuMesh gm1 = uploadModel(gl, npc1.models[0]);
            drawModel(gl, prog, gm1, Mat4::translate(-20.0f, 0.0f, 0.0f), vp, eye, texMap1, lutMap);
        }
        if (!npc2.models.empty()) {
            GpuMesh gm2 = uploadModel(gl, npc2.models[0]);
            drawModel(gl, prog, gm2, Mat4::translate(20.0f, 0.0f, 0.0f), vp, eye, texMap2, lutMap);
        }
        saveFboPng("recomp/build/out_villagers.png", W, H);
    }

    return 0;
}
