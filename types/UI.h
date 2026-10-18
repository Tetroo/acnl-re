#pragma once
#include <cstdint>
#include <cstddef>
#include <cmath>

#pragma pack(push, 1)

namespace ACNL {

// 3DS Hardware Screen Dimensions
constexpr int TOP_SCREEN_WIDTH     = 400;
constexpr int TOP_SCREEN_HEIGHT    = 240; // 5:3 aspect ratio
constexpr int BOTTOM_SCREEN_WIDTH  = 320;
constexpr int BOTTOM_SCREEN_HEIGHT = 240; // 4:3 aspect ratio

// 3DS Hardware Button Bitmasks
enum PadButtons : uint32_t {
    PAD_A          = 1U << 0,
    PAD_B          = 1U << 1,
    PAD_SELECT     = 1U << 2,
    PAD_START      = 1U << 3,
    PAD_DRIGHT     = 1U << 4,
    PAD_DLEFT      = 1U << 5,
    PAD_DUP        = 1U << 6,
    PAD_DDOWN      = 1U << 7,
    PAD_R          = 1U << 8,
    PAD_L          = 1U << 9,
    PAD_X          = 1U << 10,
    PAD_Y          = 1U << 11,
    PAD_ZL         = 1U << 14,
    PAD_ZR         = 1U << 15,
    PAD_TOUCH      = 1U << 20,
    PAD_CSTICK_R   = 1U << 24,
    PAD_CSTICK_L   = 1U << 25,
    PAD_CSTICK_U   = 1U << 26,
    PAD_CSTICK_D   = 1U << 27
};

// Device Active Bitmask (+0x1634 in Core_Input_PollAllDevices 0x0053F5B0)
enum DeviceActiveMask : uint32_t {
    DEV_PAD        = 1U << 0, // Buttons / D-Pad
    DEV_CIRCLE_PAD = 1U << 1, // Analog Circle Pad
    DEV_MOTION     = 1U << 2, // Gyroscope / Accelerometer
    DEV_TOUCH      = 1U << 3  // Touch Screen
};

// 6-byte raw touch entry from 3DS HID shared memory (+0xA8)
// Matches Core_Hid_ReadTouchEntries (0x00483100)
struct TouchScreenEntry {
    uint16_t x;     // [0..319]
    uint16_t y;     // [0..239]
    uint16_t touch; // 1 = pressed, 0 = released

    [[nodiscard]] constexpr bool IsPressed() const noexcept {
        return (touch & 1) != 0;
    }
};
static_assert(sizeof(TouchScreenEntry) == 6, "TouchScreenEntry must be exactly 6 bytes");

// 16-byte raw gamepad entry from 3DS HID shared memory (+0x00)
// Matches Core_Hid_ReadPadEntries (0x00482DE4)
struct PadEntry {
    uint32_t buttons;           // Button bitmask
    uint32_t buttonsHeld;       // Repeated / held buttons bitmask
    uint32_t touchExtra;        // Touch flag / extra state
    int16_t  circlePadX;        // [-156..+156]
    int16_t  circlePadY;        // [-156..+156]
};
static_assert(sizeof(PadEntry) == 16, "PadEntry must be exactly 16 bytes");

// Controller state snapshot computed by Core_Input_UpdateControllerState (0x00353158)
struct ControllerState {
    uint32_t held;          // Currently held buttons
    uint32_t trigger;       // Just pressed on this frame ((cur ^ prev) & ~prev)
    uint32_t release;       // Just released on this frame (prev & ~cur)
    int16_t  stickX;        // Circle Pad X [-156..+156]
    int16_t  stickY;        // Circle Pad Y [-156..+156]

    void Update(uint32_t currentButtons, int16_t x, int16_t y) noexcept {
        uint32_t prev = held;
        held = currentButtons;
        trigger = (currentButtons ^ prev) & ~prev;
        release = prev & ~currentButtons;
        stickX = x;
        stickY = y;
    }

    [[nodiscard]] constexpr bool IsHeld(PadButtons btn) const noexcept {
        return (held & btn) != 0;
    }

    [[nodiscard]] constexpr bool IsTriggered(PadButtons btn) const noexcept {
        return (trigger & btn) != 0;
    }

    [[nodiscard]] constexpr bool IsReleased(PadButtons btn) const noexcept {
        return (release & btn) != 0;
    }
};

// UI Screen Display Modes for PC Port
enum class DualScreenMode : uint8_t {
    DUAL_VERTICAL_STACK     = 0, // Top 400x240, Bottom 320x240 centered below
    DUAL_SIDE_BY_SIDE       = 1, // Top 400x240 on Left, Bottom 320x240 on Right
    SINGLE_SCREEN_PC_NATIVE = 2  // Modern 16:9 3D canvas with toggleable bottom overlay (Tab/I/M)
};

// High-level touch / mouse input state
struct TouchInputState {
    float x = 0.0f;               // Touch coordinate [0..319]
    float y = 0.0f;               // Touch coordinate [0..239]
    bool  pressed = false;        // Active touch hold
    bool  justPressed = false;    // Touched this frame
    bool  justReleased = false;   // Released this frame
    float startX = 0.0f;          // Initial touch press point
    float startY = 0.0f;
    float dragDist = 0.0f;        // Distance dragged from initial touch
    bool  isDragging = false;     // True if dragDist > 4.0 pixels

    void Update(bool isTouchActive, float rawX, float rawY) noexcept {
        justPressed  = isTouchActive && !pressed;
        justReleased = !isTouchActive && pressed;
        pressed      = isTouchActive;

        if (justPressed) {
            startX = rawX;
            startY = rawY;
            dragDist = 0.0f;
            isDragging = false;
        }

        if (pressed) {
            x = rawX;
            y = rawY;
            float dx = x - startX;
            float dy = y - startY;
            dragDist = std::sqrt(dx * dx + dy * dy);
            if (dragDist > 4.0f) {
                isDragging = true;
            }
        }
    }
};

// Utility to translate PC window coordinates to 3DS Bottom Screen touch space
class MouseTouchTranslator {
public:
    static bool WindowToBottomScreen(
        int mouseWindowX, int mouseWindowY,
        int bottomViewportX, int bottomViewportY,
        int bottomViewportW, int bottomViewportH,
        float& outTouchX, float& outTouchY) noexcept
    {
        if (mouseWindowX < bottomViewportX || mouseWindowX >= bottomViewportX + bottomViewportW ||
            mouseWindowY < bottomViewportY || mouseWindowY >= bottomViewportY + bottomViewportH) {
            return false;
        }

        float normX = static_cast<float>(mouseWindowX - bottomViewportX) / static_cast<float>(bottomViewportW);
        float normY = static_cast<float>(mouseWindowY - bottomViewportY) / static_cast<float>(bottomViewportH);

        outTouchX = normX * static_cast<float>(BOTTOM_SCREEN_WIDTH);
        outTouchY = normY * static_cast<float>(BOTTOM_SCREEN_HEIGHT);

        // Clamping to valid 3DS touchscreen resolution
        if (outTouchX < 0.0f) outTouchX = 0.0f;
        if (outTouchX > 319.0f) outTouchX = 319.0f;
        if (outTouchY < 0.0f) outTouchY = 0.0f;
        if (outTouchY > 239.0f) outTouchY = 239.0f;

        return true;
    }
};

} // namespace ACNL

#pragma pack(pop)
