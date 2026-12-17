# `Town_PollShovelTileEvent` (`0x005968BC`)

- **Address:** `0x005968BC`
- **Subsystem:** `Town`
- **Status:** `done`
- **Binary:** `exefs.elf` (EUR Multi5, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

## Summary

Polls a pending shovel tile event slot (`param_1`, stride `0x12` bytes at `DAT_009b317c`, result code at `DAT_009b318a`, status byte at `DAT_009b318b`) and clears completed slots unless the result code requires follow-up handling by [`Player_State_ShovelDig_OnUpdate`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x00674588`). `[TOOL]`

## Verified Behavior `[TOOL]`

- Reads status `uVar7 = DAT_009b318b[param_1 * 0x12]`.
- If `uVar7 == 1`: event still pending; returns `1` without clearing.
- If `uVar7 == 2`: reads result code `bVar2 = DAT_009b318a[param_1 * 0x12]`:
  - `bVar2 == 0x22`: resolves paired slot via `FUN_0059dca0()`, copies 5-byte payload, dispatches event/drop (`FUN_0059e530` or `FUN_006239f8`), and clears the paired slot.
  - When state flag `0x20` is active:
    - `bVar2 == 0x0C`: checks item category `0x36` (`0x3413`) or `0x37`/`0x38` (`0x3414..0x3416`) at `0x9B3184 + param_1 * 0x12`.
    - `bVar2 == 0x0B`: calls `FUN_0059df30(param_1)`.
  - For result codes `{ 0x02, 0x04, 0x05, 0x15, 0x17, 0x18, 0x19, 0x1A }`, returns `2` immediately (leaving the slot for caller handling).
- Otherwise (including `uVar7 == 3`), clears `DAT_009b318c`, `DAT_009b318a`, `DAT_009b318b` and returns `uVar7`.

> Note: Helper functions `FUN_0059dca0`, `FUN_0059f6a4`, `FUN_0059e820`, `FUN_0059e530`, `FUN_0059df30`, and `FUN_006239f8` have not been individually reversed yet.

## Decompiled Implementation

```c
/* [TOOL] Polls 4-slot shovel tile event queue (DAT_009b318a + slotIdx * 0x12), returns status
   0/1/2/3, handles special codes 0x0B/0x0C/0x22, and clears finished slots. */

uint Town_PollShovelTileEvent(int param_1)

{
  int iVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  undefined1 auStack_40 [28];
  
  iVar1 = param_1 * 0x12;
  uVar7 = (uint)(byte)(&DAT_009b318b)[iVar1];
  if (uVar7 != 1) {
    bVar2 = (&DAT_009b318a)[iVar1];
    if (uVar7 == 2) {
      if ((bVar2 == 0x22) && (iVar3 = FUN_0059dca0(), iVar3 != -1)) {
        iVar6 = iVar3 * 0x12;
        FUN_0059f6a4(auStack_40);
        FUN_0059e820(auStack_40,&DAT_009b317c + iVar6,5);
        iVar4 = FUN_002fc990();
        if ((iVar4 == 0) || (iVar4 = FUN_0030b860(), iVar4 != 0)) {
          FUN_0059e530(auStack_40);
        }
        else {
          FUN_006239f8(0x3a,0,auStack_40,0x16);
        }
        (&DAT_009b318c)[iVar6] = (char)iVar3;
        (&DAT_009b318a)[iVar6] = 0;
        (&DAT_009b318b)[iVar6] = 0;
      }
      uVar5 = Core_GetStateIndex();
      iVar3 = Core_CheckStateFlag(0x20,uVar5);
      if (iVar3 != 0) {
        if (bVar2 == 0xc) {
          iVar3 = Item_GetCategoryFromRecord(iVar1 + 0x9b3184);
          if ((iVar3 == 0x36) ||
             (iVar6 = Item_Slot_IsOrientationMarker(iVar1 + 0x9b3184,0x3413), iVar6 != 0)) {
            iVar3 = FUN_002fc990();
            if ((iVar3 == 0) || (iVar3 = FUN_0030b860(), iVar3 != 0)) {
              uVar7 = FUN_002fb894();
              return uVar7;
            }
          }
          else if ((((iVar3 == 0x37 || iVar3 == 0x38) ||
                    (iVar3 = Item_Slot_IsOrientationMarker(iVar1 + 0x9b3184,0x3414), iVar3 != 0)) ||
                   (iVar3 = Item_Slot_IsOrientationMarker(iVar1 + 0x9b3184,0x3415), iVar3 != 0)) ||
                  (iVar3 = Item_Slot_IsOrientationMarker(iVar1 + 0x9b3184,0x3416), iVar3 != 0)) {
            uVar7 = FUN_002fb894();
            return uVar7;
          }
        }
        else if (bVar2 == 0xb) {
          FUN_0059df30(param_1);
        }
      }
      if (bVar2 == 0x17) {
        return 2;
      }
      if (bVar2 < 0x18) {
        if (bVar2 == 2 || bVar2 == 4) {
          return 2;
        }
        if (bVar2 == 5 || bVar2 == 0x15) {
          return 2;
        }
      }
      else if ((bVar2 == 0x18 || bVar2 == 0x19) || bVar2 == 0x1a) {
        return 2;
      }
    }
    else if (uVar7 != 3) {
      return uVar7;
    }
    (&DAT_009b318c)[iVar1] = (char)param_1;
    (&DAT_009b318a)[iVar1] = 0;
    (&DAT_009b318b)[iVar1] = 0;
  }
  return uVar7;
}
```
