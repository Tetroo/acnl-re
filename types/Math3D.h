#pragma once

#include <cstdint>
#include <cmath>
#include <cstring>
#include <algorithm>

namespace acnl {

#pragma pack(push, 1)

// ============================================================================
// 3D Vector (12 bytes)
// ============================================================================
struct Vector3 {
    float x;
    float y;
    float z;

    constexpr Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    constexpr Vector3(float in_x, float in_y, float in_z) : x(in_x), y(in_y), z(in_z) {}

    // Math_Vector3_Normalize (0x0014F510)
    void Normalize() {
        float len = std::sqrt(x * x + y * y + z * z);
        if (len <= 0.0f) return;
        float inv = 1.0f / len;
        x *= inv;
        y *= inv;
        z *= inv;
    }

    // Math_Vector3_CrossProduct (0x0014F558): out = a x b
    static Vector3 CrossProduct(const Vector3& a, const Vector3& b) {
        return Vector3(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        );
    }

    // Math_Vector3_Divide (0x0014F49C): component-wise a / b
    static Vector3 Divide(const Vector3& a, const Vector3& b) {
        return Vector3(a.x / b.x, a.y / b.y, a.z / b.z);
    }

    // Math_Vector3_Scale (0x0014F4B8): out = s * v
    static Vector3 Scale(const Vector3& v, float s) {
        return Vector3(v.x * s, v.y * s, v.z * s);
    }

    // Math_Vector3_DivideScalar (0x0014F4D0): out = v * (1.0 / s)
    static Vector3 DivideScalar(const Vector3& v, float s) {
        float inv = 1.0f / s;
        return Vector3(v.x * inv, v.y * inv, v.z * inv);
    }

    // Math_Vector3_MultiplyAdd (0x0014F4F4): out = b + a * t (or ray point)
    static Vector3 MultiplyAdd(const Vector3& a, float t, const Vector3& b) {
        return Vector3(
            b.x + a.x * t,
            b.y + a.y * t,
            b.z + a.z * t
        );
    }
};
static_assert(sizeof(Vector3) == 12, "Vector3 must be exactly 12 bytes");

// ============================================================================
// 3x3 Matrix (36 bytes)
// ============================================================================
struct Matrix3x3 {
    float m[9]; // Row-major: m00, m01, m02, m10, m11, m12, m20, m21, m22

    // Math_Matrix3x3_TransformVector (0x0014F42C): out = M3x3 * v
    Vector3 TransformVector(const Vector3& v) const {
        return Vector3(
            m[0] * v.x + m[1] * v.y + m[2] * v.z,
            m[3] * v.x + m[4] * v.y + m[5] * v.z,
            m[6] * v.x + m[7] * v.y + m[8] * v.z
        );
    }
};
static_assert(sizeof(Matrix3x3) == 36, "Matrix3x3 must be exactly 36 bytes");

// ============================================================================
// 4x3 Affine Transformation Matrix (48 bytes)
// ============================================================================
// Layout in ACNL:
// Row 0: [m00, m01, m02, tx] -> indices [0, 1, 2, 3]
// Row 1: [m10, m11, m12, ty] -> indices [4, 5, 6, 7]
// Row 2: [m20, m21, m22, tz] -> indices [8, 9, 10, 11]
struct Matrix4x3 {
    float m[12];

    constexpr Matrix4x3() : m{
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f
    } {}

    // Math_Matrix4x3_Copy (0x00134540)
    void CopyFrom(const Matrix4x3& src) {
        std::memcpy(m, src.m, sizeof(m));
    }

    // Math_Matrix4x3_TransformPoint (0x0014F3F0): out = M * [x, y, z, 1]^T
    Vector3 TransformPoint(const Vector3& p) const {
        return Vector3(
            m[3]  + m[0] * p.x + m[1] * p.y + m[2] * p.z,
            m[7]  + m[4] * p.x + m[5] * p.y + m[6] * p.z,
            m[11] + m[8] * p.x + m[9] * p.y + m[10] * p.z
        );
    }

    // Math_Matrix4x3_TransformVector (0x0014F460): ignores translation components
    Vector3 TransformVector(const Vector3& v) const {
        return Vector3(
            m[0] * v.x + m[1] * v.y + m[2] * v.z,
            m[4] * v.x + m[5] * v.y + m[6] * v.z,
            m[8] * v.x + m[9] * v.y + m[10] * v.z
        );
    }

    // Math_Matrix4x3_Scale (0x005443E8): scales the 3 basis vectors without affecting translation
    void Scale(float sx, float sy, float sz) {
        m[0] *= sx; m[1] *= sy; m[2] *= sz;
        m[4] *= sx; m[5] *= sy; m[6] *= sz;
        m[8] *= sx; m[9] *= sy; m[10] *= sz;
    }

    // Math_Matrix4x3_Multiply (0x0014EF44): out = A * B
    static Matrix4x3 Multiply(const Matrix4x3& a, const Matrix4x3& b) {
        Matrix4x3 out;
        const float* pA = a.m;
        const float* pB = b.m;

        out.m[0]  = pB[0] * pA[0] + pB[4] * pA[1] + pB[8]  * pA[2];
        out.m[1]  = pB[1] * pA[0] + pB[5] * pA[1] + pB[9]  * pA[2];
        out.m[2]  = pB[2] * pA[0] + pB[6] * pA[1] + pB[10] * pA[2];
        out.m[3]  = pA[3] + pB[3] * pA[0] + pB[7] * pA[1] + pB[11] * pA[2];

        out.m[4]  = pB[0] * pA[4] + pB[4] * pA[5] + pB[8]  * pA[6];
        out.m[5]  = pB[1] * pA[4] + pB[5] * pA[5] + pB[9]  * pA[6];
        out.m[6]  = pB[2] * pA[4] + pB[6] * pA[5] + pB[10] * pA[6];
        out.m[7]  = pA[7] + pB[3] * pA[4] + pB[7] * pA[5] + pB[11] * pA[6];

        out.m[8]  = pB[0] * pA[8] + pB[4] * pA[9] + pB[8]  * pA[10];
        out.m[9]  = pB[1] * pA[8] + pB[5] * pA[9] + pB[9]  * pA[10];
        out.m[10] = pB[2] * pA[8] + pB[6] * pA[9] + pB[10] * pA[10];
        out.m[11] = pA[11] + pB[3] * pA[8] + pB[7] * pA[9] + pB[11] * pA[10];

        return out;
    }

    // Math_Matrix4x3_MakeRotationZ (0x005667A4): angle in BAM (0..0xFFFFFFFF = 0..2pi)
    static Matrix4x3 MakeRotationZ(float sinZ, float cosZ) {
        Matrix4x3 out;
        out.m[0] = cosZ;  out.m[1] = -sinZ; out.m[2] = 0.0f; out.m[3] = 0.0f;
        out.m[4] = sinZ;  out.m[5] =  cosZ; out.m[6] = 0.0f; out.m[7] = 0.0f;
        out.m[8] = 0.0f;  out.m[9] =  0.0f; out.m[10] = 1.0f; out.m[11] = 0.0f;
        return out;
    }

    // Math_Matrix4x3_MakeRotationZYX (0x00566814): R = Rx * Ry * Rz
    static Matrix4x3 MakeRotationZYX(float sx, float cx, float sy, float cy, float sz, float cz) {
        Matrix4x3 out;
        out.m[0]  = cy * cz;
        out.m[1]  = -cy * sz;
        out.m[2]  = sy;
        out.m[3]  = 0.0f;

        out.m[4]  = cz * sx * sy + cx * sz;
        out.m[5]  = cx * cz - sx * sy * sz;
        out.m[6]  = -cy * sx;
        out.m[7]  = 0.0f;

        out.m[8]  = sx * sz - cx * cz * sy;
        out.m[9]  = cz * sx + cx * sy * sz;
        out.m[10] = cx * cy;
        out.m[11] = 0.0f;
        return out;
    }

    // Math_Matrix4x3_MakeRotationYXZ (0x005668A4): R = Ry * Rx * Rz
    static Matrix4x3 MakeRotationYXZ(float sx, float cx, float sy, float cy, float sz, float cz) {
        Matrix4x3 out;
        out.m[0]  = cy * cz - sx * sy * sz;
        out.m[1]  = -cz * sx * sy - cy * sz;
        out.m[2]  = cx * sy;
        out.m[3]  = 0.0f;

        out.m[4]  = cx * sz;
        out.m[5]  = cx * cz;
        out.m[6]  = -sx;
        out.m[7]  = 0.0f;

        out.m[8]  = cz * sy + cy * sx * sz;
        out.m[9]  = cy * cz * sx - sy * sz;
        out.m[10] = cx * cy;
        out.m[11] = 0.0f;
        return out;
    }

    // Math_Matrix4x3_Orthonormalize (0x00566934): Gram-Schmidt orthonormalization
    void Orthonormalize(int colA, int colB) {
        int colC = 3 - colA - colB;

        // Vector A
        float lenA = std::sqrt(m[colA] * m[colA] + m[colA + 4] * m[colA + 4] + m[colA + 8] * m[colA + 8]);
        if (lenA > 0.0f) {
            float invA = 1.0f / lenA;
            m[colA] *= invA;
            m[colA + 4] *= invA;
            m[colA + 8] *= invA;
        }

        // Vector C = A x B
        float cx = m[colA + 4] * m[colB + 8] - m[colA + 8] * m[colB + 4];
        float cy = m[colA + 8] * m[colB]     - m[colA]     * m[colB + 8];
        float cz = m[colA]     * m[colB + 4] - m[colA + 4] * m[colB];

        float lenC = std::sqrt(cx * cx + cy * cy + cz * cz);
        if (lenC > 0.0f) {
            float invC = 1.0f / lenC;
            m[colC]     = cx * invC;
            m[colC + 4] = cy * invC;
            m[colC + 8] = cz * invC;
        }

        // Vector B = C x A
        m[colB]     = m[colC + 4] * m[colA + 8] - m[colC + 8] * m[colA + 4];
        m[colB + 4] = m[colC + 8] * m[colA]     - m[colC]     * m[colA + 8];
        m[colB + 8] = m[colC]     * m[colA + 4] - m[colC + 4] * m[colA];
    }

    // Gfx_Matrix4x3_PackGpuUniform (0x00148918): packs for PICA200 GPU uniform register stream
    void PackGpuUniform(uint32_t* cmdBuffer, uint32_t regHeader) const {
        cmdBuffer[1]  = regHeader;
        cmdBuffer[4]  = *reinterpret_cast<const uint32_t*>(&m[0]);
        cmdBuffer[3]  = *reinterpret_cast<const uint32_t*>(&m[1]);
        cmdBuffer[2]  = *reinterpret_cast<const uint32_t*>(&m[2]);
        cmdBuffer[0]  = *reinterpret_cast<const uint32_t*>(&m[3]);
        cmdBuffer[8]  = *reinterpret_cast<const uint32_t*>(&m[4]);
        cmdBuffer[7]  = *reinterpret_cast<const uint32_t*>(&m[5]);
        cmdBuffer[6]  = *reinterpret_cast<const uint32_t*>(&m[6]);
        cmdBuffer[5]  = *reinterpret_cast<const uint32_t*>(&m[7]);
        cmdBuffer[12] = *reinterpret_cast<const uint32_t*>(&m[8]);
        cmdBuffer[11] = *reinterpret_cast<const uint32_t*>(&m[9]);
        cmdBuffer[10] = *reinterpret_cast<const uint32_t*>(&m[10]);
        cmdBuffer[9]  = *reinterpret_cast<const uint32_t*>(&m[11]);
    }
};
static_assert(sizeof(Matrix4x3) == 48, "Matrix4x3 must be exactly 48 bytes");

// ============================================================================
// Bounding Sphere (16 bytes)
// ============================================================================
struct BoundingSphere {
    float x;
    float y;
    float z;
    float radius;

    constexpr BoundingSphere() : x(0.0f), y(0.0f), z(0.0f), radius(0.0f) {}
    constexpr BoundingSphere(float in_x, float in_y, float in_z, float in_r)
        : x(in_x), y(in_y), z(in_z), radius(in_r) {}
};
static_assert(sizeof(BoundingSphere) == 16, "BoundingSphere must be exactly 16 bytes");

// ============================================================================
// Camera Frustum & Culling Context (0x00743CFC)
// ============================================================================
struct CameraFrustum {
    float coeffs[32];

    // Camera_CheckFrustumIntersection (0x00743CFC)
    // Returns true (1) if sphere intersects or is inside frustum, false (0) if culled
    bool CheckIntersection(const BoundingSphere& sphere) const {
        float sx = sphere.x;
        float sy = sphere.y;
        float sz = sphere.z;
        float sr = sphere.radius;

        // View Z projection
        float zView = coeffs[8] * sx + coeffs[9] * sy + coeffs[10] * sz + coeffs[11];

        // Near / Far axial clipping test
        if ((coeffs[0x1C] < zView - sr) || (zView + sr < coeffs[0x1D])) {
            return false;
        }

        // View X projection & Left / Right plane tests
        float xView = coeffs[0] * sx + coeffs[1] * sy + coeffs[2] * sz + coeffs[3];
        if (sr < xView * coeffs[0x0C] + zView * coeffs[0x0E]) {
            return false;
        }
        if (sr < xView * coeffs[0x10] + zView * coeffs[0x12]) {
            return false;
        }

        // View Y projection & Top / Bottom plane tests
        float yView = coeffs[4] * sx + coeffs[5] * sy + coeffs[6] * sz + coeffs[7];
        if (sr < yView * coeffs[0x15] + zView * coeffs[0x16]) {
            return false;
        }
        if (sr < yView * coeffs[0x19] + zView * coeffs[0x1A]) {
            return false;
        }

        return true;
    }
};

// ============================================================================
// Fast 24-bit Interpolated Sin/Cos LUT Helper (0x0014F580)
// ============================================================================
inline void EvaluateSinCosInterpolated(uint32_t bamAngle, float& outSin, float& outCos) {
    // 32-bit BAM (Binary Angle Measurement): 0x00000000..0xFFFFFFFF = [0, 2*pi)
    double angleRad = (static_cast<double>(bamAngle) / 4294967296.0) * (2.0 * 3.14159265358979323846);
    outSin = static_cast<float>(std::sin(angleRad));
    outCos = static_cast<float>(std::cos(angleRad));
}

#pragma pack(pop)

} // namespace acnl
