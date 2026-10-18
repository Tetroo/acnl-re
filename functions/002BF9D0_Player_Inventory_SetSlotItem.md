# `Player_Inventory_SetSlotItem` (0x002BF9D0)

## 1. Overview
- **Subsystem:** Player / Inventory
- **Role:** Sets or replaces an item in one of the player's 16 pocket inventory slots, dispatching change notifications and updating lucky item / fortune state.
- **Address:** `0x002BF9D0`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to player inventory / pockets buffer (at active player offset `+0x6bd0`).
- `param_2` (`uint`): Slot index (`0 <= param_2 < 16`).
- `param_3` (`undefined4`): Item descriptor to write.
- `param_4` (`undefined4`): Slot status flag.
- `param_5` (`int`): Notification trigger flag.
- **Return Value:** `1` on successful write, `0` on invalid slot index.

## 3. Algorithm & Behavior
1. Calls [`Player_Inventory_WriteSlotDirect`](../functions/003221F8_Player_Inventory_WriteSlotDirect.md) (`0x003221F8`) to write the item and update status byte at `+0x40`.
2. If `param_5 != 0`, notifies listeners registered at `param_1 + 0x50` via `FUN_006ee784`.
3. If modifying the active player's inventory (`DAT_00aae14c + 0x6bd0 == param_1`):
   - Updates player fortune / lucky item modifiers via `FUN_005c57b8` and `FUN_0023e174`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4
Player_Inventory_SetSlotItem(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_1c [4];
  
  FUN_002fc29c(auStack_1c);
  iVar1 = Player_Inventory_WriteSlotDirect(param_1,param_2,param_3,param_4,auStack_1c);
  if (iVar1 == 0) {
    return 0;
  }
  if (param_5 != 0) {
    FUN_006ee784(param_1 + 0x50,auStack_1c,0);
    FUN_006ee784(param_1 + 0x50,param_3,0);
  }
  if ((DAT_00aae14c != 0) && (DAT_00aae14c + 0x6bd0 == param_1)) {
    FUN_005c57b8();
    iVar1 = Core_ReadGameStateFlag();
    if ((iVar1 != 3) && (iVar1 = FUN_0023e174(param_1), iVar1 != 0)) {
      uVar2 = FUN_002fb894();
      return uVar2;
    }
  }
  return 1;
}
```
