#pragma once
#include <cstdint>
#include <array>

namespace acnl::item {

using ItemId = uint16_t;

// ============================================================================
// Special Item Sentinel Values
// ============================================================================
inline constexpr ItemId ITEM_EMPTY         = 0x7FFE; // In memory empty slot (or 0x0000 depending on context)
inline constexpr ItemId ITEM_NONE          = 0x0000;
inline constexpr ItemId ITEM_BURIED_FOSSIL = 0x008E;
inline constexpr ItemId ITEM_BURIED_PITFALL= 0x008F;
inline constexpr ItemId ITEM_BURIED_GYROID = 0x0090;

// ============================================================================
// Item Categories & Ranges
// ============================================================================
enum class ItemCategory : uint8_t {
    Empty        = 0,
    Tool         = 1,
    Furniture    = 2,
    Clothing     = 3,
    Flora        = 4,  // Flowers, Trees, Bushes, Weeds
    Fauna        = 5,  // Insects, Fish, Deep-sea creatures
    FossilGyroid = 6,
    MailPresent  = 7,
    Miscellaneous= 8
};

// ============================================================================
// Player Pocket Inventory (16 Slots)
// ============================================================================
#pragma pack(push, 1)

struct InventorySlot {
    ItemId itemId;
    uint16_t flags; // customization / state / flags
};
static_assert(sizeof(InventorySlot) == 4, "InventorySlot must be 4 bytes");

struct PlayerPockets {
    std::array<InventorySlot, 16> slots; // 16 inventory pockets (64 bytes)
};
static_assert(sizeof(PlayerPockets) == 64, "PlayerPockets must be exactly 64 bytes");

// Equipped item slot
struct EquippedItem {
    ItemId itemId;
    uint16_t state;
};

// ============================================================================
// Equipment / Tool Subtypes ([TOOL] 0x003117E8 Item_GetEquipSubtype)
// ============================================================================
enum class EquipSubtype : uint8_t {
    None          = 0x00,
    Eyewear       = 0x01, ///< Glasses, frames
    Axe           = 0x02, ///< Rental axe, Axe, Silver axe, Golden axe
    FishingRod    = 0x03, ///< Rental rod, Fishing rod, Silver rod, Golden rod
    Net           = 0x04, ///< Rental net, Net, Silver net, Golden net
    Shovel        = 0x05, ///< Rental shovel, Shovel, Silver shovel, Golden shovel
    WateringCan   = 0x06, ///< Rental can, Watering can, Silver can, Golden can
    Dandelion     = 0x07, ///< Dandelion puffs (blowable)
    Umbrella      = 0x08, ///< Parasols, umbrellas
    ToyHammer     = 0x09, ///< Toy hammer
    Slingshot     = 0x0A, ///< Slingshot, Silver slingshot, Golden slingshot
    Sparkler      = 0x0B, ///< Sparkler, Roman candle
    PartyPopper   = 0x0C, ///< Party popper
    BubbleWand    = 0x0D, ///< Bubble wand
    Balloon       = 0x0E, ///< Balloons (flies away on tumble)
    Megaphone     = 0x0F, ///< Megaphone
    TakeoutDrink  = 0x10, ///< Coffee, Fizzy apple juice (spills on tumble)
    Pinwheel      = 0x11, ///< Pinwheels
    Beans         = 0x12, ///< Throwing beans
    FoodIceCream  = 0x13, ///< Soft-serve ice cream, good-luck roll
    Tweeter       = 0x14, ///< Party noisemaker horn
    MysteryBag    = 0x15, ///< Santa sack, mystery bag
    GlowWand      = 0x16, ///< Glow wands
    Dress         = 0x18, ///< Full outfits, dresses (0x18..0x1A)
    Shirt         = 0x1B, ///< Tops, shirts, tees (0x1B..0x1D)
    Wetsuit       = 0x1E, ///< Diving wet suits
    Bottoms       = 0x20, ///< Pants, shorts, skirts (0x20..0x22)
    Shoes         = 0x23, ///< Shoes, boots (0x23..0x25)
    Socks         = 0x26, ///< Socks, tights (0x26..0x28)
    Headwear      = 0x29, ///< Hats, caps, wigs, helmets, masks (0x29..0x30, King Tut @ 0x2B)
};

// ============================================================================
// Item Parameter Record (30 Bytes from Item/Param/Item.bin)
// [TOOL] Verified from 0x00535200 (Item_GetParamRecord) & 0x005347F4
// ============================================================================
struct ItemParamRecord {
    uint16_t primaryPrice;       // +0x00: Buy/Sell base price
    uint16_t secondaryPrice;     // +0x02: Secondary value / catalog price
    uint8_t  paramCategory;      // +0x04: Kind/Category reference
    uint8_t  subCategory;        // +0x05: Subcategory / group
    uint8_t  theme;              // +0x06: Feng Shui / Interior theme
    uint8_t  style;              // +0x07: Style classification
    uint8_t  color1;             // +0x08: Primary color code
    uint8_t  color2;             // +0x09: Secondary color code
    uint8_t  category;           // +0x0A: Item category ([TOOL] 0x002FCBC4 Item_GetCategoryFromRecord)
    uint8_t  dropTypeId;         // +0x0B: Drop model type ([TOOL] 0x00535138 Item_ResolveDropModelName)
    uint16_t outfitId;           // +0x0C: Outfit reference ID
    uint8_t  flags1;             // +0x0E: General flags (orderable, lucky, etc.)
    EquipSubtype equipSubtype;   // +0x0F: Equipment subtype ([TOOL] 0x003117E8 Item_GetEquipSubtype)
    uint16_t flags2;             // +0x10: Interactive flags (sit, lamp, table surface)
    uint16_t sizeX;              // +0x12: Placement footprint X
    uint16_t sizeZ;              // +0x14: Placement footprint Z
    uint16_t rsv16;              // +0x16: Reserved
    uint16_t rsv18;              // +0x18: Reserved
    uint8_t  rsv1A[4];           // +0x1A..+0x1E: Trailing attributes
};
static_assert(sizeof(ItemParamRecord) == 30, "ItemParamRecord must be exactly 30 bytes");

#pragma pack(pop)

// ============================================================================
// Item Indexing Constants & Helpers
// [TOOL] 0x00767DB8 (Item_GetIndexFromItemId) & 0x005360B0 (Item_LoadModelByItemId)
// ============================================================================
inline constexpr uint16_t ITEM_BASE_ID   = 0x2000;
inline constexpr uint32_t ITEM_MAX_COUNT = 0x172B; // 5,931 items

/// [TOOL] 0x00767DB8: Converts ItemId to 0-based index or returns -1
inline constexpr int32_t getItemIndex(ItemId id) noexcept {
    uint32_t sanitized = (id & 0x7FFF);
    if (sanitized >= ITEM_BASE_ID && (sanitized - ITEM_BASE_ID) < ITEM_MAX_COUNT) {
        return static_cast<int32_t>(sanitized - ITEM_BASE_ID);
    }
    return -1;
}

} // namespace acnl::item

