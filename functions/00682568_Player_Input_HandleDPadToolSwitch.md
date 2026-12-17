# `Player_Input_HandleDPadToolSwitch` (`0x00682568`)

- **Address:** `0x00682568`
- **Subsystem:** `Player`
- **Status:** `done`
- **Binary:** `exefs.elf` (EUR Multi5, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

## Summary

Handles D-Pad tool switching input from the player's input bitmask at `param_1 + 0x91A`. `[TOOL]`

## Verified Behavior `[TOOL]`

- Requires `*(char *)(param_1 + 0x91F) != 0` and bit 1 of `*(byte *)(param_1 + 0x174)` set.
- `uVar2 = *(byte *)(param_1 + 0x91A)`:
  - **Bit 2 (`(int)(uVar2 << 0x1D) < 0`)**: Cycles pocket tools forward via [`Player_Inventory_CycleToolForward`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x005BF6EC`, state `DAT_00aae154`), checks `!Item_Slot_IsEmpty`, and equips via [`Player_RequestEquipHandItem`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x005C0BC4`).
  - **Bit 1 (`(int)(uVar2 << 0x1E) < 0`)**: Cycles pocket tools backward via [`Player_Inventory_CycleToolBackward`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x005BF384`) and equips via `0x005C0BC4`.
  - **Bit 3 (`(int)(uVar2 << 0x1C) < 0`, when `param_2 != 0`)**: Unequips the current hand item into pockets (`&DAT_0095afdc` empty slot via `Player_RequestEquipHandItem`) or transitions to FSM state `0x1B` when `FUN_0030bb04` succeeds.

## Decompiled Implementation

```c
/* [TOOL] Handles D-Pad tool switching (bits 1/2/3 at player +0x91A): cycles tools forward/backward
   via 0x005BF6EC/0x005BF384, unequips tool on D-Pad Down via 0x005C0BC4 or FSM state 0x1B. */

undefined4
Player_Input_HandleDPadToolSwitch(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined *puVar5;
  undefined4 local_18;
  
  uVar4 = 0;
  if (*(char *)(param_1 + 0x91f) != '\0') {
    local_18 = param_4;
    if ((int)((uint)*(byte *)(param_1 + 0x173) << 0x1b) < 0) {
      uVar2 = 0;
      do {
        bVar1 = (&DAT_008419f8)[uVar2 * 2];
        if ((bVar1 < 7) &&
           ((*(byte *)(param_1 + 0x91a + (uint)(bVar1 >> 3)) >> (bVar1 & 7) & 1) != 0)) {
          iVar3 = FUN_0065d1d8(param_1,(&DAT_008419f9)[uVar2 * 2]);
          if (iVar3 != 0) {
            return 1;
          }
          break;
        }
        uVar2 = uVar2 + 1;
      } while (uVar2 < 4);
    }
    if (-1 < (int)((uint)*(byte *)(param_1 + 0x174) << 0x1e)) {
      return 0;
    }
    uVar2 = (uint)*(byte *)(param_1 + 0x91a);
    if ((int)(uVar2 << 0x1d) < 0) {
      Player_Inventory_CycleToolForward(&local_18,&DAT_00aae154);
      iVar3 = Item_Slot_IsEmpty(&local_18);
    }
    else {
      if (-1 < (int)(uVar2 << 0x1e)) {
        if (param_2 == 0) {
          return 0;
        }
        if (-1 < (int)(uVar2 << 0x1c)) {
          return 0;
        }
        iVar3 = FUN_002fe938(*(undefined1 *)(param_1 + 0x1ac));
        if (iVar3 == 0 || iVar3 == -0x6bd0) {
          uVar2 = 0;
        }
        else {
          uVar2 = FUN_007231c8();
          uVar2 = uVar2 >> 0x1f;
        }
        if ((*(byte *)(param_1 + 0x8c5) & 1) != 0) {
          return 0;
        }
        if (uVar2 == 0) {
          iVar3 = FUN_005bf274(&DAT_00aae154);
          if (iVar3 == 0) {
            return 0;
          }
          uVar4 = Player_RequestEquipHandItem(&DAT_0095afdc,1,0,local_18);
          return uVar4;
        }
        if ((int)((uint)*(byte *)(param_1 + 0x172) << 0x1e) < 0) {
          puVar5 = &DAT_0095afdc;
        }
        else {
          puVar5 = (undefined *)FUN_0070d5c4();
        }
        FUN_002fc9c4(&local_18,puVar5);
        iVar3 = FUN_0030f764(&local_18);
        if (iVar3 == 0) {
          iVar3 = FUN_0030bb04(&local_18);
          if (iVar3 == 0) {
            return 0;
          }
          uVar4 = Player_Fsm_TransitionState(param_1,0x1b,0);
          return uVar4;
        }
        uVar4 = Player_RequestEquipHandItem(&DAT_0095afdc,1,0);
        return uVar4;
      }
      Player_Inventory_CycleToolBackward(&local_18,&DAT_00aae154);
      iVar3 = Item_Slot_IsEmpty(&local_18);
    }
    if (iVar3 != 0) {
      return 0;
    }
    uVar4 = Player_RequestEquipHandItem(&local_18,1,0);
  }
  return uVar4;
}
```
