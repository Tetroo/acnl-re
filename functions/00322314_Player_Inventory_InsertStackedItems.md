# `Player_Inventory_InsertStackedItems` (0x00322314)

## 1. Overview
- **Subsystem:** Player / Inventory
- **Role:** Inserts stacked/multi-count items (such as harvested fruit) into the player's 16 pocket slots, packaging complete bundles of 10 into baskets (`0x228C`) and remainder quantities into partial baskets (`0x2282 + remainder`), or merging them into existing partial baskets.
- **Address:** `0x00322314`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to the player's 16-slot pocket inventory buffer.
- `param_2` (`uint`): Total item count to insert (e.g., number of fruit units).
- **Return Value:** `1` on successful insertion of all items, or error code returned by underlying insertion routines.

## 3. Algorithm & Stacking Logic
1. **Division into Full 10-Item Baskets:**
   - Computes number of full baskets: `uVar10 = param_2 / 10`.
   - Iterates up to `uVar10` times:
     - Prepares a full wicker fruit basket descriptor with ID `0x228C` via `FUN_002fcc14(&local_3c, 0x228c)`.
     - Scans slots 0..15 for the first available slot (`puVar11 = param_1 + uVar8 * 4`).
     - Writes the basket directly into the slot using [`Player_Inventory_WriteSlotDirect`](../functions/003221F8_Player_Inventory_WriteSlotDirect.md) (`0x003221F8`).
2. **Remainder Calculation:**
   - Computes leftover items: `uVar10 = param_2 - (full_baskets * 10)`.
3. **Empty Slot Insertion vs. Partial Basket Merging:**
   - If an empty slot is available (`uVar3 != 0`), creates a partial basket with ID `0x2282 + uVar10` via `FUN_002fcc14(&local_48, (uVar10 + 0x2282) & 0xffff)` and calls [`Player_Inventory_FindEmptySlotAndInsert`](../functions/00322118_Player_Inventory_FindEmptySlotAndInsert.md) (`0x00322118`).
   - Otherwise, scans all 16 slots for existing fruit baskets (type check `FUN_002fcbc4() == 0x39`):
     - Reads current stack count `cVar2 = FUN_0030b854(param_1 + uVar3 * 4)`.
     - Computes headroom: `-0x74 - cVar2`.
     - Merges incoming items into the best candidate slot, topping it off to full basket `0x228C` or updating the partial count and writing back via `Player_Inventory_WriteSlotDirect`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Player_Inventory_InsertStackedItems(int param_1,uint param_2)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  byte *pbVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  undefined *puVar11;
  uint uVar12;
  undefined *unaff_r10;
  undefined4 local_48;
  undefined4 *local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  int iStack_2c;
  uint local_28;
  
  iStack_2c = param_1;
  local_28 = param_2;
  uVar3 = FUN_007234fc(param_1,param_2 * -0x33333333);
  uVar10 = param_2 / 10;
  if (uVar3 <= param_2 / 10) {
    uVar10 = uVar3;
  }
  if (uVar10 != 0) {
    unaff_r10 = &DAT_0095afdc;
  }
  uVar12 = 0;
  if (uVar10 != 0) {
    do {
      FUN_002fcc14(&local_3c,0x228c);
      local_44 = &local_3c;
      uVar8 = 0;
      local_40 = 0;
      local_48 = 0;
      do {
        if (uVar8 < 0x10) {
          puVar11 = (undefined *)(param_1 + uVar8 * 4);
          iVar4 = FUN_002fcb84(puVar11);
          if ((iVar4 == 0) && (iVar4 = FUN_00768858(puVar11), iVar4 == 0)) goto LAB_003223b0;
        }
        else {
LAB_003223b0:
          puVar11 = unaff_r10;
        }
        iVar4 = FUN_002fcb84(puVar11);
        if (iVar4 != 0) {
          if (-1 < (int)uVar8) {
            Player_Inventory_WriteSlotDirect(param_1,uVar8,local_44,local_40);
          }
          break;
        }
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0x10);
      uVar3 = uVar3 - 1;
      uVar12 = uVar12 + 1;
    } while (uVar12 < uVar10);
  }
  uVar10 = local_28 + uVar10 * -10;
  if (uVar10 != 0) {
    if (uVar3 != 0) {
      FUN_002fcc14(&local_48,uVar10 + 0x2282 & 0xffff);
      uVar5 = Player_Inventory_FindEmptySlotAndInsert(param_1,&local_48,0);
      return uVar5;
    }
    uVar3 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_34 = 0;
    do {
      iVar4 = FUN_002fcbc4();
      if (iVar4 == 0x39) {
        cVar2 = FUN_0030b854(param_1 + uVar3 * 4);
        *(char *)((int)&local_40 + uVar3) = -0x74 - cVar2;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x10);
    uVar3 = 0;
    do {
      iVar9 = 0;
      iVar4 = 0;
      iVar7 = 0xf;
      pbVar6 = (byte *)((int)&local_40 + 1);
      do {
        if (*(byte *)((int)&local_40 + iVar9) < *pbVar6) {
          iVar9 = iVar4 + 1;
        }
        iVar7 = iVar7 + -1;
        iVar4 = iVar4 + 1;
        pbVar6 = pbVar6 + 1;
      } while (iVar7 != 0);
      if (uVar10 < *(byte *)((int)&local_40 + iVar9)) {
        iVar4 = FUN_0030b854(param_1 + iVar9 * 4);
        FUN_002fcc14(&local_44,iVar4 + uVar10 & 0xffff);
        local_48 = 0;
        Player_Inventory_WriteSlotDirect(param_1,iVar9,&local_44,0);
        return 1;
      }
      FUN_002fcc14(&local_44,0x228c);
      local_48 = 0;
      Player_Inventory_WriteSlotDirect(param_1,iVar9,&local_44,0);
      bVar1 = *(byte *)((int)&local_40 + iVar9);
      *(undefined1 *)((int)&local_40 + iVar9) = 0;
      uVar10 = uVar10 - bVar1;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x10);
  }
  return 1;
}
```
