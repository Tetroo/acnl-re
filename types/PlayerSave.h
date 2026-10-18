#pragma once
#include <cstdint>
#include <array>

namespace acnl::save {

#pragma pack(push, 1)

/**
 * @brief Individual item slot representation (4 bytes).
 */
struct ItemSlot {
    uint16_t itemId;     ///< Item ID (0x7FFE = Empty / None)
    uint8_t  stackCount; ///< Fruit stack count (1..9), or 0
    uint8_t  flags;      ///< Bit 7: Wrapped in present paper, Bit 6: Attached letter
};
static_assert(sizeof(ItemSlot) == 4, "ItemSlot must be 4 bytes");

/**
 * @brief Obfuscated ABD / Bank Account Balance structure (8 bytes).
 * Managed by Player_Abd_SetBalance (0x003035C4) & Player_Abd_GetBalance (0x00303700).
 */
struct AbdEncryptedBalance {
    uint32_t encryptedValue;
    uint16_t key;
    uint8_t  shift;
    uint8_t  checksum;
};
static_assert(sizeof(AbdEncryptedBalance) == 8, "AbdEncryptedBalance must be 8 bytes");

/**
 * @brief Player Equipment Slots (8 slots = 32 bytes, offset +0x000A in dSvPlayer).
 * [TOOL] FUN_0020C528, FUN_00719804..FUN_007198C8
 */
struct PlayerEquipment {
    ItemSlot hat;          ///< +0x00 (+0x000A): Headwear / Hat (Tag 1 / 0x63)
    ItemSlot accessory;    ///< +0x04 (+0x000E): Glasses / Mask / Accessory (Tag 2 / 0x64)
    ItemSlot shirt;        ///< +0x08 (+0x0012): Shirt / Top / Dress (Tag 3 / 0x5E, 0x5F)
    ItemSlot pants;        ///< +0x0C (+0x0016): Pants / Bottom (Tag 4 / 0x60)
    ItemSlot socks;        ///< +0x10 (+0x001A): Socks / Hosiery (Tag 5 / 0x61)
    ItemSlot shoes;        ///< +0x14 (+0x001E): Shoes / Footwear (Tag 6 / 0x62)
    ItemSlot heldTool;     ///< +0x18 (+0x0022): Held tool / Umbrella
    ItemSlot wetsuit;      ///< +0x1C (+0x0026): Diving Wetsuit (Tag 0x5D)
};
static_assert(sizeof(PlayerEquipment) == 32, "PlayerEquipment must be 32 bytes");

/**
 * @brief Custom Pro Design Pattern (0x870 = 2,160 bytes).
 */
struct CustomDesignPattern {
    uint8_t data[0x870];
};
static_assert(sizeof(CustomDesignPattern) == 0x870, "CustomDesignPattern must be 2,160 bytes");

/**
 * @brief Primary Player Save Struct (0xA480 = 42,112 bytes).
 * Stored at offset 0x000A0 + (playerIndex * 0xA480) in garden_plus.dat.
 */
struct dSvPlayer {
    // ========================================================================
    // SECTION 1: Profile & Appearance (0x0000 .. 0x6B87, CRC32 at +0x0000)
    // Checked by Save_Player_ValidateProfileCrc32 (FUN_00711BEC)
    // ========================================================================
    uint32_t            crc32_profile;         ///< +0x0000: CRC32 of offset 0x0004..0x6B87 (0x6B84 bytes)
    uint8_t             statusFlags;           ///< +0x0004: Player status flags
    uint8_t             styleFlags0;           ///< +0x0005: Internal style flags
    uint8_t             baseGender;            ///< +0x0006: Base gender (0 = Male, 1 = Female)
    uint8_t             hairColor;             ///< +0x0007: Hair color ID (0..15)
    uint8_t             hairStyle;             ///< +0x0008: Hair style ID (0..15)
    uint8_t             faceStyle;             ///< +0x0009: Face appearance ID (0..11, Rover tree)
    PlayerEquipment     equipment;             ///< +0x000A .. +0x0029: 8 Equipped item slots (32 bytes)
    uint8_t             equipFlag;             ///< +0x002A: Equipment state flag (set to 1 by FUN_0020C528)
    uint8_t             pad2B;                 ///< +0x002B: Alignment padding
    CustomDesignPattern designs[10];           ///< +0x002C: 10 Custom Pro Designs (10 * 0x870 = 0x5460 bytes)
    uint8_t             unk_postDesign[0x11A]; ///< +0x548C: Post-design player state (282 bytes)
    uint16_t            playerName[10];        ///< +0x55A6: Player Name (UTF-16, max 8 chars + null)
    uint16_t            playerId;              ///< +0x55BA: Player ID
    uint16_t            townName[10];          ///< +0x55BC: Town Name (UTF-16, max 8 chars + null)
    uint16_t            townId;                ///< +0x55D0: Town ID
    uint8_t             badgesAndStats[0x15B6];///< +0x55D2 .. +0x6B87: Encyclopedia, badges, TPC, debt (5558 bytes)

    // ========================================================================
    // SECTION 2: Inventory, Wallet & Storage (0x6B88 .. 0xA47F, CRC32 at +0x6B88)
    // Checked by FUN_00719328 (Save_CalculateCrc32_SaveBuffer over 0x38F4 bytes)
    // ========================================================================
    uint32_t            crc32_inventory;       ///< +0x6B88: CRC32 of offset 0x6B8C..0xA47F (0x38F4 bytes)
    AbdEncryptedBalance abdSavings;            ///< +0x6B8C: ABD Bank Savings Account (up to 999,999,999 Bells)
    AbdEncryptedBalance meowCoupons;           ///< +0x6B94: Welcome amiibo MEOW Coupons
    AbdEncryptedBalance islandMedals;          ///< +0x6B9C: Tortimer Island Medals
    AbdEncryptedBalance unkCurrency;           ///< +0x6BA4: Secondary currency / points balance
    uint8_t             walletPad[0x24];       ///< +0x6BAC: Padding & transaction state (36 bytes)
    ItemSlot            pockets[16];           ///< +0x6BD0: 16 Pocket Inventory Item Slots (64 bytes)
    uint8_t             pocketFlags[16];       ///< +0x6C10: 16 Pocket Status Flags / Stack counts (16 bytes)
    uint8_t             inventoryTail[0x2E8];  ///< +0x6C20: Inventory sub-object state (744 bytes)
    AbdEncryptedBalance walletBells;           ///< +0x6F08: Wallet Bells in pocket (up to 99,999 Bells)
    uint8_t             mailAndStorage[0x3570];///< +0x6F10 .. +0xA47F: 10 Pocket Letters, closet (13,680 bytes)
};
static_assert(sizeof(dSvPlayer) == 0xA480, "dSvPlayer must be exactly 0xA480 (42,112 bytes)");

#pragma pack(pop)

} // namespace acnl::save
