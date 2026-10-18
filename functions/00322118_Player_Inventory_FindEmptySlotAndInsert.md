# `Player_Inventory_FindEmptySlotAndInsert` (0x00322118)

## 1. Overview
- **Subsystem:** Player / Inventory
- **Role:** Scans the 16 pocket slots in order (0..15), identifies the first unoccupied slot, and writes the incoming item.
- **Address:** `0x00322118`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to player inventory structure.
- `param_2` (`undefined4`): Item descriptor to insert.
- `param_3` (`undefined4`): Status flag (0 = normal, 2 = gift).
- `param_4` (`undefined4`): Previous slot contents recipient.
- **Return Value:** `1` if an empty slot was found and filled, `0` if all 16 slots are full.

## 3. Algorithm & Behavior
1. Iterates slot counter `uVar3` from `0` to `15` (`uVar3 < 0x10`):
   - Computes slot pointer: `puVar4 = param_1 + uVar3 * 4`.
   - Tests if slot is empty using emptiness check `FUN_002fcb84(puVar4)`.
   - If empty (`iVar1 != 0`):
     - Calls [`Player_Inventory_WriteSlotDirect`](../functions/003221F8_Player_Inventory_WriteSlotDirect.md) (`0x003221F8`).
     - Returns result (`1`).
2. If loop terminates with `uVar3 >= 16`, returns `0` (Inventory full error).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Player_Inventory_FindEmptySlotAndInsert(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined *puVar4;
  
  uVar3 = 0;
  do {
    if (uVar3 < 0x10) {
      puVar4 = (undefined *)(param_1 + uVar3 * 4);
      iVar1 = FUN_002fcb84(puVar4);
      if ((iVar1 == 0) && (iVar1 = FUN_00768858(puVar4), iVar1 == 0)) goto LAB_00322168;
    }
    else {
LAB_00322168:
      puVar4 = &DAT_0095afdc;
    }
    iVar1 = FUN_002fcb84(puVar4);
    if (iVar1 != 0) {
      if ((int)uVar3 < 0) {
        return 0;
      }
      uVar2 = Player_Inventory_WriteSlotDirect(param_1,uVar3,param_2,param_3,param_4);
      return uVar2;
    }
    uVar3 = uVar3 + 1;
    if (0xf < uVar3) {
      return 0;
    }
  } while( true );
}
```
