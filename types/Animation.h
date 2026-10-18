#pragma once
#include <cstdint>
#include <cmath>

#pragma pack(push, 1)

// ============================================================================
// STAGE 6: ANIMATION, SKELETAL RIGGING & WIND DYNAMICS (1:1 CTR Native)
// ============================================================================

// --- 6.1 UV Water & Material Animation ---
struct MaterialAnimHeader {
    uint32_t magic;         // 'CANM' (0x4D4E4143)
    uint32_t sectionSize;
    uint16_t version;
    uint8_t  isLooping;      // 1 = cyclic loop, 0 = clamp
    uint8_t  coordinatorCount;
    float    startFrame;
    float    endFrame;
    float    playRate;       // Standard river/ocean speed = 2.0f (0x40000000)
};

// Cyclic frame wrapping (Gfx_Anim_WrapFrameLoop 0x004D3B60)
inline float Gfx_Anim_WrapFrameLoop(float start, float end, float current) {
    float delta = end - start;
    if (delta != 0.0f) {
        float t = current - start;
        if (t < 0.0f) {
            float f = std::floor(-t / delta);
            t += (f + 1.0f) * delta;
        }
        return start + std::fmod(t, delta);
    }
    return start;
}

// Clamped frame (Gfx_Anim_ClampFrame 0x004D3BEC)
inline float Gfx_Anim_ClampFrame(float start, float end, float current) {
    if (current > end) return end;
    if (current < start) return start;
    return current;
}

// --- 6.2 Skeletal Animation & 18-Bone Player Rig ---
enum class PlayerBoneId : uint8_t {
    Root   = 0,
    Base   = 1,
    Chest  = 2,
    LArm1  = 3,
    LArm2  = 4,
    LHand  = 5,
    RArm1  = 6,
    RArm2  = 7,
    RHand  = 8,
    Head   = 9,
    Feel   = 10,
    Waist  = 11,
    LFoot1 = 12,
    LFoot2 = 13,
    LFoot3 = 14,
    RFoot1 = 15,
    RFoot2 = 16,
    RFoot3 = 17,
    Count  = 18
};

// 32-byte Animated Channel Track (Animation_EvaluateSkeletalTrack 0x004D4220)
struct SkeletalChannelTrack {
    float    initScale[3];      // +0x00: Default scale X, Y, Z
    int32_t  interpolationType; // +0x0C: 0=Constant, 1=Linear, 2=Hermite
    uint32_t keyframeCount;    // +0x10: Number of frames
    int32_t  timestampsOffset;  // +0x14: Relative pointer to float frame times
    int32_t  valuesOffset;      // +0x18: Relative pointer to values & slopes
    uint32_t flags;             // +0x1C
};
static_assert(sizeof(SkeletalChannelTrack) == 0x20, "SkeletalChannelTrack must be exactly 32 bytes");

// 18-byte Animation Registry Entry from AnimParam.bin (HumanAnim_GetParamRecordByIndex 0x006E4748)
struct HumanAnimParamEntry {
    uint16_t animId;            // +0x00: 0..629 (0x275)
    uint16_t durationFrames;    // +0x02: Total duration
    uint16_t transitionFrames;  // +0x04: Crossfade blend duration
    uint16_t flags;             // +0x06
    uint8_t  reserved[7];       // +0x08
    uint8_t  bankAndPriority;   // +0x0F: [7:4] = Bank ID (0..13), [3:0] = Priority tier
    uint16_t sfxTriggerFrame;   // +0x10: Frame index to trigger vocalization/footstep
};
static_assert(sizeof(HumanAnimParamEntry) == 0x12, "HumanAnimParamEntry must be exactly 18 bytes");

// 16-byte Runtime Animation Descriptor (HumanAnim_GetAnimationRecordByIndex 0x0076E96C)
struct HumanAnimRuntimeRecord {
    void*    bodySklAnimTrack;  // +0x00: Base body bone animation (e.g. nml_walk1, scoop_wait1)
    void*    faceBlendTrack1;   // +0x04: Primary facial expression
    void*    faceBlendTrack2;   // +0x08: Secondary blink / mouth track
    void*    faceBlendTrack3;   // +0x0C: Auxiliary accessory animation
};
static_assert(sizeof(HumanAnimRuntimeRecord) == 0x10, "HumanAnimRuntimeRecord must be exactly 16 bytes");

// --- 6.3 Dual-Harmonic Wind Dynamics & Foliage Sway ---
struct WindGustSlot {
    uint32_t activeFrame;       // DAT_009aa638: Current elapsed frame
    uint8_t  state;             // DAT_00951130: State (10 = idle)
    uint32_t attackFrame;       // DAT_009aa64c: Attack keyframe
    uint32_t peakFrame;         // DAT_009aa660: Peak wind force keyframe
    uint32_t decayFrame;        // DAT_009aa674: Decay keyframe
};

// Wind envelope evaluation (Weather_UpdateWindGustsAndHarmonics 0x001E7E98)
inline float CalculateGustWeight(uint32_t frame, uint32_t attack, uint32_t peak, uint32_t decay) {
    if (frame < attack || frame >= decay) return 0.0f;
    float ratio;
    if (frame < peak) {
        ratio = static_cast<float>(peak - frame) / static_cast<float>(peak - attack);
    } else {
        ratio = static_cast<float>(frame - peak) / static_cast<float>(decay - peak);
    }
    return 1.0f - ratio;
}

#pragma pack(pop)
