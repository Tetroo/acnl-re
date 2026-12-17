#pragma once

namespace acnl::hle::pica200 {

inline const char* PICA200_VERTEX_SHADER_GLSL = R"glsl(
#version 330 core
layout(location = 0) in vec3 a_Pos;
layout(location = 1) in vec3 a_Norm;
layout(location = 2) in vec4 a_Color;
layout(location = 3) in vec2 a_UV0;
layout(location = 4) in vec2 a_UV1;

uniform mat4 u_MVP;
uniform mat4 u_Model;
uniform mat3 u_NormalMat;

out vec3 v_WorldPos;
out vec3 v_Normal;
out vec4 v_Color;
out vec2 v_UV0;
out vec2 v_UV1;

void main() {
    vec4 wp = u_Model * vec4(a_Pos, 1.0);
    v_WorldPos = wp.xyz;
    v_Normal   = normalize(u_NormalMat * a_Norm);
    v_Color    = a_Color;
    v_UV0      = a_UV0;
    v_UV1      = a_UV1;
    gl_Position = u_MVP * vec4(a_Pos, 1.0);
}
)glsl";

// Full 6-stage PICA200 TEV Combiner + Fragment Lighting + AlphaTest
inline const char* PICA200_FRAGMENT_SHADER_GLSL = R"glsl(
#version 330 core
in vec3 v_WorldPos;
in vec3 v_Normal;
in vec4 v_Color;
in vec2 v_UV0;
in vec2 v_UV1;

uniform sampler2D u_Tex0;
uniform sampler2D u_Tex1;
uniform sampler2D u_Tex2;
uniform int u_HasTex0;
uniform int u_HasTex1;
uniform int u_HasTex2;
uniform int  u_TexCoordSrc[3];
uniform vec3 u_TexCoordRow0[3];
uniform vec3 u_TexCoordRow1[3];

// Lighting & LUT
uniform vec3  u_LightDir;
uniform vec3  u_CameraPos;
uniform vec3  u_LightDiffuse;
uniform vec3  u_LightAmbient;
uniform vec3  u_LightSpecular0;
uniform vec3  u_LightSpecular1;
uniform vec4  u_MatEmission;
uniform vec4  u_MatAmbient;
uniform vec4  u_MatDiffuse;
uniform vec4  u_MatSpecular0;
uniform vec4  u_MatSpecular1;
uniform int   u_EnableFragLighting;
uniform sampler2D u_LutD0;
uniform int   u_HasLutD0;
uniform int   u_LutD0Input;
uniform float u_LutD0Scale;
uniform int   u_LutD0Signed;
uniform sampler2D u_LutD1;
uniform int   u_HasLutD1;
uniform int   u_LutD1Input;
uniform float u_LutD1Scale;
uniform int   u_LutD1Signed;

// TEV 6 stages (packed uniforms)
// Each stage: ivec4(src0, src1, src2, combineOp) and ivec4(op0, op1, op2, scale)
uniform ivec4 u_TevRgbA[6];
uniform ivec4 u_TevRgbB[6];
uniform ivec4 u_TevAlphaA[6];
uniform ivec4 u_TevAlphaB[6];
uniform vec4  u_TevConstColor[6];
uniform vec4  u_TevBufferColor;
uniform ivec2 u_TevWriteBuffer[6]; // x: writeRgb, y: writeAlpha

// Alpha Test
uniform int   u_AlphaTestEnable;
uniform int   u_AlphaTestFunc; // 0=Never..7=GEqual
uniform float u_AlphaTestRef;

out vec4 FragColor;

vec4 getTevSource(int srcId, vec4 prev, vec4 prevBuf, vec4 constCol, vec4 primCol, vec4 fragPrim, vec4 fragSec, vec4 t0, vec4 t1, vec4 t2) {
    if (srcId == 0)  return primCol;
    if (srcId == 1)  return fragPrim;
    if (srcId == 2)  return fragSec;
    if (srcId == 3)  return t0;
    if (srcId == 4)  return t1;
    if (srcId == 5)  return t2;
    if (srcId == 13) return prevBuf;
    if (srcId == 14) return constCol;
    return prev; // 15
}

vec3 applyColorOp(vec4 c, int op) {
    if (op == 0)  return c.rgb;
    if (op == 1)  return 1.0 - c.rgb;
    if (op == 2)  return vec3(c.a);
    if (op == 3)  return vec3(1.0 - c.a);
    if (op == 4)  return vec3(c.r);
    if (op == 5)  return vec3(1.0 - c.r);
    if (op == 8)  return vec3(c.g);
    if (op == 9)  return vec3(1.0 - c.g);
    if (op == 12) return vec3(c.b);
    if (op == 13) return vec3(1.0 - c.b);
    return c.rgb;
}

float applyAlphaOp(vec4 c, int op) {
    if (op == 0) return c.a;
    if (op == 1) return 1.0 - c.a;
    if (op == 2) return c.r;
    if (op == 3) return 1.0 - c.r;
    if (op == 4) return c.g;
    if (op == 5) return 1.0 - c.g;
    if (op == 6) return c.b;
    if (op == 7) return 1.0 - c.b;
    return c.a;
}

vec3 combineRgb(vec3 s0, vec3 s1, vec3 s2, int op) {
    if (op == 0) return s0;
    if (op == 1) return s0 * s1;
    if (op == 2) return clamp(s0 + s1, 0.0, 1.0);
    if (op == 3) return clamp(s0 + s1 - 0.5, 0.0, 1.0);
    if (op == 4) return mix(s1, s0, s2);
    if (op == 5) return clamp(s0 - s1, 0.0, 1.0);
    if (op == 6 || op == 7) return vec3(clamp(4.0 * dot(s0 - 0.5, s1 - 0.5), 0.0, 1.0));
    if (op == 8) return clamp(s0 * s1 + s2, 0.0, 1.0);
    if (op == 9) return clamp((s0 + s1) * s2, 0.0, 1.0);
    return s0;
}

float combineAlpha(float s0, float s1, float s2, int op) {
    if (op == 0) return s0;
    if (op == 1) return s0 * s1;
    if (op == 2) return clamp(s0 + s1, 0.0, 1.0);
    if (op == 3) return clamp(s0 + s1 - 0.5, 0.0, 1.0);
    if (op == 4) return mix(s1, s0, s2);
    if (op == 5) return clamp(s0 - s1, 0.0, 1.0);
    if (op == 8) return clamp(s0 * s1 + s2, 0.0, 1.0);
    if (op == 9) return clamp((s0 + s1) * s2, 0.0, 1.0);
    return s0;
}

bool passAlphaTest(float a) {
    if (u_AlphaTestEnable == 0) return true;
    if (u_AlphaTestFunc == 0) return false;
    if (u_AlphaTestFunc == 1) return true;
    if (u_AlphaTestFunc == 2) return abs(a - u_AlphaTestRef) < (0.5 / 255.0);
    if (u_AlphaTestFunc == 3) return abs(a - u_AlphaTestRef) >= (0.5 / 255.0);
    if (u_AlphaTestFunc == 4) return a < u_AlphaTestRef;
    if (u_AlphaTestFunc == 5) return a <= u_AlphaTestRef;
    if (u_AlphaTestFunc == 6) return a > u_AlphaTestRef;
    if (u_AlphaTestFunc == 7) return a >= u_AlphaTestRef;
    return true;
}

vec2 evalTexCoord(int idx) {
    vec2 baseUv = (u_TexCoordSrc[idx] == 1) ? v_UV1 : v_UV0;
    return vec2(
        u_TexCoordRow0[idx].x * baseUv.x + u_TexCoordRow0[idx].y * baseUv.y + u_TexCoordRow0[idx].z,
        u_TexCoordRow1[idx].x * baseUv.x + u_TexCoordRow1[idx].y * baseUv.y + u_TexCoordRow1[idx].z
    );
}

float getLutInput(int sel, vec3 N, vec3 L, vec3 V, vec3 H) {
    if (sel == 0) return dot(N, H); // NH
    if (sel == 1) return dot(V, H); // VH
    if (sel == 2) return dot(N, V); // NV
    if (sel == 3) return dot(L, N); // LN
    return dot(N, H);
}

float samplePicaLut(sampler2D lutTex, float x, int isSigned) {
    float idx;
    if (isSigned == 0) {
        idx = clamp(abs(x), 0.0, 1.0) * 255.0;
    } else {
        if (x >= 0.0) {
            idx = clamp(x, 0.0, 1.0) * 127.0;
        } else {
            idx = clamp(256.0 + clamp(x, -1.0, 0.0) * 128.0, 128.0, 255.0);
        }
    }
    return texture(lutTex, vec2((idx + 0.5) / 256.0, 0.5)).r;
}

void main() {
    vec4 t0 = (u_HasTex0 != 0) ? texture(u_Tex0, evalTexCoord(0)) : vec4(1.0);
    vec4 t1 = (u_HasTex1 != 0) ? texture(u_Tex1, evalTexCoord(1)) : vec4(1.0);
    vec4 t2 = (u_HasTex2 != 0) ? texture(u_Tex2, evalTexCoord(2)) : vec4(1.0);

    vec4 primCol = v_Color;
    vec4 fragPrim = vec4(1.0);
    vec4 fragSec  = vec4(0.0, 0.0, 0.0, 1.0);

    if (u_EnableFragLighting != 0) {
        vec3 N = normalize(v_Normal);
        vec3 L = normalize(u_LightDir);
        vec3 V = normalize(u_CameraPos - v_WorldPos);
        vec3 H = normalize(L + V);
        float ndotl = max(dot(N, L), 0.0);
        vec3 amb = u_MatEmission.rgb + u_MatAmbient.rgb * u_LightAmbient;
        vec3 dif = u_MatDiffuse.rgb * u_LightDiffuse * ndotl;
        fragPrim = vec4(clamp(amb + dif, 0.0, 1.0), u_MatDiffuse.a);

        vec3 specSum = vec3(0.0);
        if (u_HasLutD0 != 0) {
            float d0 = samplePicaLut(u_LutD0, getLutInput(u_LutD0Input, N, L, V, H), u_LutD0Signed) * u_LutD0Scale;
            specSum += u_MatSpecular0.rgb * u_LightSpecular0 * d0;
        }
        if (u_HasLutD1 != 0) {
            float d1 = samplePicaLut(u_LutD1, getLutInput(u_LutD1Input, N, L, V, H), u_LutD1Signed) * u_LutD1Scale;
            specSum += u_MatSpecular1.rgb * u_LightSpecular1 * d1;
        }
        fragSec = vec4(clamp(specSum, 0.0, 1.0), 1.0);
    }

    vec4 prev = primCol;
    vec4 prevBuf = u_TevBufferColor;

    for (int i = 0; i < 6; ++i) {
        vec4 cc = u_TevConstColor[i];
        vec4 r0 = getTevSource(u_TevRgbA[i].x, prev, prevBuf, cc, primCol, fragPrim, fragSec, t0, t1, t2);
        vec4 r1 = getTevSource(u_TevRgbA[i].y, prev, prevBuf, cc, primCol, fragPrim, fragSec, t0, t1, t2);
        vec4 r2 = getTevSource(u_TevRgbA[i].z, prev, prevBuf, cc, primCol, fragPrim, fragSec, t0, t1, t2);

        vec3 c0 = applyColorOp(r0, u_TevRgbB[i].x);
        vec3 c1 = applyColorOp(r1, u_TevRgbB[i].y);
        vec3 c2 = applyColorOp(r2, u_TevRgbB[i].z);
        vec3 resRgb = clamp(combineRgb(c0, c1, c2, u_TevRgbA[i].w) * float(u_TevRgbB[i].w), 0.0, 1.0);

        vec4 a0 = getTevSource(u_TevAlphaA[i].x, prev, prevBuf, cc, primCol, fragPrim, fragSec, t0, t1, t2);
        vec4 a1 = getTevSource(u_TevAlphaA[i].y, prev, prevBuf, cc, primCol, fragPrim, fragSec, t0, t1, t2);
        vec4 a2 = getTevSource(u_TevAlphaA[i].z, prev, prevBuf, cc, primCol, fragPrim, fragSec, t0, t1, t2);

        float f0 = applyAlphaOp(a0, u_TevAlphaB[i].x);
        float f1 = applyAlphaOp(a1, u_TevAlphaB[i].y);
        float f2 = applyAlphaOp(a2, u_TevAlphaB[i].z);
        float resA = clamp(combineAlpha(f0, f1, f2, u_TevAlphaA[i].w) * float(u_TevAlphaB[i].w), 0.0, 1.0);

        prev = vec4(resRgb, resA);

        if (u_TevWriteBuffer[i].x != 0) prevBuf.rgb = prev.rgb;
        if (u_TevWriteBuffer[i].y != 0) prevBuf.a   = prev.a;
    }

    if (!passAlphaTest(prev.a)) {
        discard;
    }

    FragColor = prev;
}
)glsl";

} // namespace acnl::hle::pica200
