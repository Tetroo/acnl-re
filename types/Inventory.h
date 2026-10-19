#pragma once
#include <cstdint>
#include <array>

namespace acnl::inventory {

#pragma pack(push, 1)

/**
 * @brief Individual item descriptor in player pockets (4 bytes).
 */
struct PocketSlot {
    uint16_t item_id;     // 16-bit Item ID (0x7FFE = Empty)
    union {
        uint8_t sub_data;
        uint8_t stack_count;
    };
    union {
        uint8_t item_flags;
        uint8_t flags;
    };
};
static_assert(sizeof(PocketSlot) == 4, "PocketSlot must be 4 bytes");

/**
 * @brief Player pockets container (16 slots = 64 bytes).
 * Stored inside Player save struct in garden_plus.dat.
 */
struct PlayerPockets {
    std::array<PocketSlot, 16> slots;

    static constexpr size_t   SlotCount       = 16;
    static constexpr uint8_t  MaxFruitStack   = 9;
    static constexpr uint16_t EmptyItemId     = 0x7FFE;
    static constexpr uint16_t BasketFullId    = 0x228C; // 10-fruit basket
    static constexpr uint16_t BasketBaseId    = 0x2282; // Partial basket base (0x2282 + count)

    [[nodiscard]] bool isSlotEmpty(size_t index) const {
        if (index >= SlotCount) return false;
        return slots[index].item_id == EmptyItemId;
    }

    [[nodiscard]] bool canStack(size_t index, uint16_t itemId) const {
        if (index >= SlotCount) return false;
        if (slots[index].item_id != itemId) return false;
        uint8_t count = slots[index].stack_count == 0 ? 1 : slots[index].stack_count;
        return count < MaxFruitStack;
    }
};
static_assert(sizeof(PlayerPockets) == 64, "PlayerPockets must be 64 bytes");

/**
 * @brief Full runtime inventory memory buffer at Player + 0x6BD0.
 */
struct PlayerInventoryRuntime {
    std::array<PocketSlot, 16> slots;        // +0x00 .. +0x3F (64 bytes)
    std::array<uint8_t, 16>    status_flags; // +0x40 .. +0x4F (16 bytes: 0=normal, 2=wrapped gift)
    uint32_t                   listener_head;// +0x50
    uint32_t                   listener_tail;// +0x54
    uint32_t                   listener_count;//+0x58
};
static_assert(sizeof(PlayerInventoryRuntime) == 92, "PlayerInventoryRuntime header layout mismatch");

#pragma pack(pop)

} // namespace acnl::inventory
