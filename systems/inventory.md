# Inventory & Pocket Management System

## 1. Overview
- **Subsystem:** Player / Inventory
- **Binary Binding:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)
- **Buffer Location:** Active player offset `+0x6BD0` in player runtime memory and `garden_plus.dat`.

---

## 2. Pocket Data Structures & Memory Layout

The player pocket inventory consists of a contiguous block at `param_1` (`PlayerInstance + 0x6BD0`):

| Offset Range | Size | Description |
|---|---|---|
| `+0x00` .. `+0x3F` | 64 bytes | 16 Item Slots (4 bytes per slot, stride `0x04`). Empty = `0x7FFE`. |
| `+0x40` .. `+0x4F` | 16 bytes | 16 Status / Flag Bytes (1 byte per slot). `0` = Standard, `2` = Wrapped Gift (`0x0053526C`). |
| `+0x50` .. `+0x5C` | 12 bytes | Listener notification list head (`0x006EE784`) for UI refresh dispatch. |

---

## 3. Core Decompiled Functions

### 3.1 Direct Slot Write: [`Player_Inventory_WriteSlotDirect`](../functions/003221F8_Player_Inventory_WriteSlotDirect.md) (`0x003221F8`)
- Bounds-checks slot index `param_2 < 0x10`.
- Copies 4-byte descriptor via `FUN_002fc978(param_1 + slot * 4, &item)`.
- Updates status byte at `param_1 + slot + 0x40` (value `2` if gift present, else `param_4`).
- Automatically registers newly obtained items into the T&T catalog via `FUN_006b63c8`.

### 3.2 Empty Slot Insertion: [`Player_Inventory_FindEmptySlotAndInsert`](../functions/00322118_Player_Inventory_FindEmptySlotAndInsert.md) (`0x00322118`)
- Iterates slots 0 through 15 (`uVar3 < 0x10`).
- Tests emptiness with `FUN_002fcb84(param_1 + slot * 4)`.
- Dispatches to `Player_Inventory_WriteSlotDirect` on the first available empty slot.
- Returns `0` if all 16 slots are full.

### 3.3 Stacked Fruit & Basket Mechanics: [`Player_Inventory_InsertStackedItems`](../functions/00322314_Player_Inventory_InsertStackedItems.md) (`0x00322314`)
- **Division into Full 10-Item Baskets:**
  - Calculates `full_baskets = param_2 / 10`.
  - For each full basket: generates full wicker fruit basket item ID `0x228C` (`FUN_002fcc14(&item, 0x228c)`) and writes into an empty slot.
- **Remainder Baskets:**
  - Computes leftover items: `remainder = count % 10`.
  - If empty slot available: generates partial basket item ID `0x2282 + remainder` and calls `Player_Inventory_FindEmptySlotAndInsert`.
  - If no empty slots: scans existing slots for matching fruit baskets (`FUN_002fcbc4() == 0x39`), checks available room (`-0x74 - current_count`), and merges remainder items into the slot (capping at `0x228C` or updating the partial basket ID).

### 3.4 Slot Set with Fortune Trigger: [`Player_Inventory_SetSlotItem`](../functions/002BF9D0_Player_Inventory_SetSlotItem.md) (`0x002BF9D0`)
- Invokes `Player_Inventory_WriteSlotDirect`.
- If active player (`DAT_00aae14c + 0x6bd0 == param_1`), triggers daily luck evaluation (`FUN_005c57b8`, `FUN_0023e174`) to apply or cancel lucky item modifiers.

---

## 4. Equipped Hand Tools & Actor Factory

- **Actor ID 622 (`BsHandItem`):**
  - Factory Constructor: [`Actor_Factory_CreateBsHandItem`](../functions/007EA090_Actor_Factory_CreateBsHandItem.md) (`0x007EA090`) allocates 516 bytes (`0x204`).
  - Primary Initializer: [`Item_BsHandItem_ctor`](../functions/0018FC08_Item_BsHandItem_ctor.md) (`0x0018FC08`) binds vtable `0x008E9B84`.
  - Subcomponent at offset `+0x14`: 120 bytes (`0x78`) tool physics and interaction state (`FUN_00301d9c`).
