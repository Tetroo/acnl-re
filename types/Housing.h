#pragma once
#include <cstdint>
#include <cstddef>

#pragma pack(push, 1)

namespace ACNL {

enum RoomIndex : uint8_t {
    ROOM_MAIN     = 0,
    ROOM_2F       = 1,
    ROOM_BASEMENT = 2,
    ROOM_RIGHT    = 3, // East Wing
    ROOM_LEFT     = 4, // West Wing
    ROOM_BACK     = 5, // North Wing
    ROOM_COUNT    = 6
};

enum RoomTier : uint8_t {
    ROOM_TIER_4X4      = 0,
    ROOM_TIER_UNBUILT  = 1,
    ROOM_TIER_6X6      = 2,
    ROOM_TIER_8X8      = 3,
    ROOM_TIER_INACTIVE = 5
};

enum FurnitureOrientation : uint8_t {
    FURNITURE_ROT_0   = 0, // 0 deg   (Marker 0x7FF8)
    FURNITURE_ROT_90  = 1, // 90 deg  (Marker 0x7FF9)
    FURNITURE_ROT_180 = 2, // 180 deg (Marker 0x7FFA)
    FURNITURE_ROT_270 = 3  // 270 deg (Marker 0x7FFB)
};

constexpr uint16_t ITEM_EMPTY_SLOT          = 0x7FFE;
constexpr uint16_t ITEM_ROT_MARKER_BASE     = 0x7FF8; // 0x7FF8..0x7FFB

// 4-byte packed furniture slot
struct FurnitureSlot {
    uint16_t itemId;           // Item ID (0x7FFE = empty, 0x7FF8..0x7FFB = orientation/child marker)
    uint16_t customization;    // Fabric / variation / flags

    [[nodiscard]] constexpr bool IsEmpty() const noexcept {
        return (itemId & 0x7FFF) == ITEM_EMPTY_SLOT;
    }

    [[nodiscard]] constexpr bool IsOrientationMarker() const noexcept {
        uint16_t masked = itemId & 0x7FFF;
        return masked >= ITEM_ROT_MARKER_BASE && masked <= (ITEM_ROT_MARKER_BASE + 3);
    }

    [[nodiscard]] constexpr FurnitureOrientation GetMarkerOrientation() const noexcept {
        return static_cast<FurnitureOrientation>((itemId & 0x7FFF) - ITEM_ROT_MARKER_BASE);
    }
};
static_assert(sizeof(FurnitureSlot) == 4, "FurnitureSlot must be 4 bytes");

// 770-byte (0x302) Room Record
struct RoomRecord {
    int16_t lightingCoeffs[12];             // +0x000: 12 short coefficients for ambient lighting
    uint8_t unk18[2];                       // +0x018: Reserved/padding
    uint8_t lightingRGBA[4];                 // +0x01A: Quantized ambient light color (R, G, B, A)
    uint8_t roomTier;                       // +0x01E: Room size tier (0=4x4, 2=6x6, 3=8x8, 1=unbuilt)
    uint8_t expansionPending;               // +0x01F: 1 = expansion queued for 6:00 AM turnover
    uint16_t wallFloorFlags;                // +0x020: Wallpaper / Flooring flags
    uint16_t occupancyBitmask[2][16];       // +0x022: 64B bitmap: 2 layers x 16 rows of 16-bit masks
    FurnitureSlot floorGrid[10][10];        // +0x062: 400B: 10x10 floor furniture grid
    FurnitureSlot layerGrid[8][8];          // +0x1F2: 256B: 8x8 wall-mounted / tabletop grid
    uint8_t roomMeta[16];                   // +0x2F2: Room metadata (audio track, tune ID, etc.)

    // Tests 1-bit tile occupancy in the 16x16 grid (matches Town_HouseTestTileBitmapBit 0x00751BE8)
    [[nodiscard]] constexpr bool TestOccupancy(uint8_t x, uint8_t y, uint8_t layer) const noexcept {
        return ((occupancyBitmask[layer & 1][y & 0xF] >> (x & 0xF)) & 1) != 0;
    }

    // Sets or clears 1-bit occupancy (matches Town_HouseSetTileBitmapBit 0x003197CC)
    void SetOccupancy(uint8_t x, uint8_t y, uint8_t layer, bool occupied) noexcept {
        uint16_t bit = static_cast<uint16_t>(1U << (x & 0xF));
        if (occupied) {
            occupancyBitmask[layer & 1][y & 0xF] |= bit;
        } else {
            occupancyBitmask[layer & 1][y & 0xF] &= ~bit;
        }
    }
};
static_assert(sizeof(RoomRecord) == 0x302, "RoomRecord must be exactly 770 (0x302) bytes");

// 4,648-byte (0x1228) Player House Record (4 player houses in town)
struct PlayerHouseRecord {
    RoomRecord rooms[ROOM_COUNT];           // +0x0000: 6 rooms x 770B = 4,620B
    uint8_t exteriorMetadata[28];           // +0x120C: 28B exterior styling (roof, facade, mailbox, door)
};
static_assert(sizeof(PlayerHouseRecord) == 0x1228, "PlayerHouseRecord must be exactly 4648 (0x1228) bytes");

} // namespace ACNL

#pragma pack(pop)
