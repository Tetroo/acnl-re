#pragma once

#include <cmath>
#include <array>
#include "../../types/Actor.h"

namespace acnl::gfx {

struct Matrix4x4 {
    std::array<float, 16> m{};

    static Matrix4x4 identity() {
        Matrix4x4 mat;
        mat.m[0] = 1.0f; mat.m[5] = 1.0f; mat.m[10] = 1.0f; mat.m[15] = 1.0f;
        return mat;
    }

    static Matrix4x4 perspective(float fovRadians, float aspect, float nearZ, float farZ) {
        Matrix4x4 mat;
        float tanHalfFov = std::tan(fovRadians * 0.5f);
        mat.m[0] = 1.0f / (aspect * tanHalfFov);
        mat.m[5] = 1.0f / tanHalfFov;
        mat.m[10] = -(farZ + nearZ) / (farZ - nearZ);
        mat.m[11] = -1.0f;
        mat.m[14] = -(2.0f * farZ * nearZ) / (farZ - nearZ);
        return mat;
    }

    static Matrix4x4 lookAt(const Vector3& eye, const Vector3& target, const Vector3& up) {
        Vector3 f = { target.x - eye.x, target.y - eye.y, target.z - eye.z };
        float flen = std::sqrt(f.x * f.x + f.y * f.y + f.z * f.z);
        if (flen > 0.0f) { f.x /= flen; f.y /= flen; f.z /= flen; }

        Vector3 s = { f.y * up.z - f.z * up.y, f.z * up.x - f.x * up.z, f.x * up.y - f.y * up.x };
        float slen = std::sqrt(s.x * s.x + s.y * s.y + s.z * s.z);
        if (slen > 0.0f) { s.x /= slen; s.y /= slen; s.z /= slen; }

        Vector3 u = { s.y * f.z - s.z * f.y, s.z * f.x - s.x * f.z, s.x * f.y - s.y * f.x };

        Matrix4x4 mat = identity();
        mat.m[0] = s.x; mat.m[4] = s.y; mat.m[8]  = s.z;
        mat.m[1] = u.x; mat.m[5] = u.y; mat.m[9]  = u.z;
        mat.m[2] = -f.x; mat.m[6] = -f.y; mat.m[10] = -f.z;
        mat.m[12] = -(s.x * eye.x + s.y * eye.y + s.z * eye.z);
        mat.m[13] = -(u.x * eye.x + u.y * eye.y + u.z * eye.z);
        mat.m[14] = f.x * eye.x + f.y * eye.y + f.z * eye.z;
        return mat;
    }
};

class Camera {
public:
    Camera() {
        updateMatrices();
    }

    void setPosition(const Vector3& pos) { m_position = pos; updateMatrices(); }
    void setTarget(const Vector3& target) { m_target = target; updateMatrices(); }
    void setAspectRatio(float aspect) { m_aspectRatio = aspect; updateMatrices(); }
    void setFov(float fovDegrees) { m_fovDegrees = fovDegrees; updateMatrices(); }

    [[nodiscard]] const Matrix4x4& getViewMatrix() const { return m_viewMatrix; }
    [[nodiscard]] const Matrix4x4& getProjectionMatrix() const { return m_projMatrix; }
    [[nodiscard]] const Vector3& getPosition() const { return m_position; }

    // Follow player smoothly in cylinder drum space
    void followCylinderTarget(const Vector3& targetPos, float worldZ, float deltaSeconds) {
        constexpr float ACRE_WIDTH = 512.0f;
        constexpr float PI = 3.141592653589793f;
        float angle = (worldZ / ACRE_WIDTH) * (PI / 3.0f);

        // Cylinder surface normal (points outwards/upwards from cylinder)
        Vector3 norm = { 0.0f, std::cos(angle), std::sin(angle) };
        // Cylinder surface tangent (points along ground towards South / larger Z)
        Vector3 tang = { 0.0f, -std::sin(angle), std::cos(angle) };

        // Authentic ACNL camera offsets: 140 above ground normal, 210 behind south tangent
        constexpr float hCam = 140.0f;
        constexpr float dCam = 210.0f;
        constexpr float hLook = 24.0f;
        constexpr float dLook = 30.0f;

        Vector3 desiredPos = {
            targetPos.x,
            targetPos.y + hCam * norm.y + dCam * tang.y,
            targetPos.z + hCam * norm.z + dCam * tang.z
        };

        Vector3 lookTarget = {
            targetPos.x,
            targetPos.y + hLook * norm.y - dLook * tang.y,
            targetPos.z + hLook * norm.z - dLook * tang.z
        };

        float t = std::min(1.0f, deltaSeconds * 8.0f);
        m_position.x += (desiredPos.x - m_position.x) * t;
        m_position.y += (desiredPos.y - m_position.y) * t;
        m_position.z += (desiredPos.z - m_position.z) * t;

        m_target.x += (lookTarget.x - m_target.x) * t;
        m_target.y += (lookTarget.y - m_target.y) * t;
        m_target.z += (lookTarget.z - m_target.z) * t;

        m_up.x += (norm.x - m_up.x) * t;
        m_up.y += (norm.y - m_up.y) * t;
        m_up.z += (norm.z - m_up.z) * t;
        float ulen = std::sqrt(m_up.x * m_up.x + m_up.y * m_up.y + m_up.z * m_up.z);
        if (ulen > 0.0001f) {
            m_up.x /= ulen; m_up.y /= ulen; m_up.z /= ulen;
        }

        updateMatrices();
    }

    // Follow player smoothly (flat plane fallback)
    void followTarget(const Vector3& targetPos, float deltaSeconds) {
        // ACNL classic camera offset: Behind and above the player
        Vector3 desiredPos = {
            targetPos.x,
            targetPos.y + 140.0f,
            targetPos.z + 210.0f
        };
        Vector3 lookTarget = {
            targetPos.x,
            targetPos.y + 24.0f,
            targetPos.z - 30.0f
        };

        float t = std::min(1.0f, deltaSeconds * 8.0f);
        m_position.x += (desiredPos.x - m_position.x) * t;
        m_position.y += (desiredPos.y - m_position.y) * t;
        m_position.z += (desiredPos.z - m_position.z) * t;

        m_target.x += (lookTarget.x - m_target.x) * t;
        m_target.y += (lookTarget.y - m_target.y) * t;
        m_target.z += (lookTarget.z - m_target.z) * t;

        m_up = {0.0f, 1.0f, 0.0f};
        updateMatrices();
    }

private:
    void updateMatrices() {
        m_viewMatrix = Matrix4x4::lookAt(m_position, m_target, m_up);
        float fovRad = m_fovDegrees * (3.14159265f / 180.0f);
        m_projMatrix = Matrix4x4::perspective(fovRad, m_aspectRatio, 10.0f, 5000.0f);
    }

    Vector3 m_position{0.0f, 450.0f, 550.0f};
    Vector3 m_target{0.0f, 50.0f, 0.0f};
    Vector3 m_up{0.0f, 1.0f, 0.0f};
    float m_aspectRatio{400.0f / 240.0f};
    float m_fovDegrees{45.0f};
    Matrix4x4 m_viewMatrix{};
    Matrix4x4 m_projMatrix{};
};

} // namespace acnl::gfx
