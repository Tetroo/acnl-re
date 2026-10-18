# `Weather_BsShootingStarMgr_Init` (0x002C9964)

## 1. Overview
- **Subsystem:** Weather / Shooting Stars
- **Role:** Initializes the shooting star manager singleton `DAT_0094F614`, setting up the 4 concurrent shooting star slots, positional audio emitters, and generating the initial minute spawn schedule.
- **Address:** `0x002C9964`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsShootingStarMgr` actor instance (932 bytes / `0x3A4`).
- **Return Value:**
  - `2`: Successfully initialized and registered as global active manager.
  - `1`: State ineligible or secondary instance ignored.

## 3. Data Layout & Initialization Loop
- **4 Shooting Star Slots Loop (`iVar2 < 4`):**
  - Lifetime timer array at `param_1 + 0x210`: zeroes remaining frames.
  - Positional audio emitters at `param_1 + iVar2 * 0x60 + 0x224`: initializes 3D audio emitter via `FUN_00250358` and sets mode `1` via `FUN_0020ad0c`.
  - Active wish status byte at `param_1 + iVar2 + 0x220`: reset to `0`.
- **Global Singleton Binding:**
  - Checks world state flags (ensures outdoor gameplay state).
  - Assigns global singleton pointer: `DAT_0094F614 = param_1`.
  - Generates initial 60-minute spawn schedule via [`Weather_BsShootingStarMgr_GenerateMinuteSchedule`](../functions/002C9334_Weather_BsShootingStarMgr_GenerateMinuteSchedule.md) (`0x002C9334`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Weather_BsShootingStarMgr_Init(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  iVar2 = 0;
  do {
    *(undefined4 *)(param_1 + iVar2 * 4 + 0x210) = 0;
    local_28 = 0;
    local_24 = 0;
    iVar3 = param_1 + iVar2 * 0x60;
    local_20 = 0;
    FUN_00250358(iVar3 + 0x224,&local_28);
    FUN_0020ad0c(iVar3 + 0x224,1);
    iVar3 = param_1 + iVar2;
    iVar2 = iVar2 + 1;
    *(undefined1 *)(iVar3 + 0x220) = 0;
  } while (iVar2 < 4);
  uVar1 = Core_GetStateIndex();
  iVar2 = Core_CheckStateFlag(4,uVar1);
  if (iVar2 != 0) {
    uVar1 = Core_GetStateIndex();
    iVar2 = Core_CheckStateFlag(0x20,uVar1);
    if (iVar2 == 0) {
      uVar1 = Core_GetStateIndex();
      iVar2 = Core_CheckStateFlag(0x200,uVar1);
      if (iVar2 == 0) {
        uVar1 = Core_GetStateIndex();
        iVar2 = Core_CheckStateFlag(0x400,uVar1);
        if (iVar2 == 0) {
          uVar1 = Core_GetStateIndex();
          iVar2 = Core_CheckStateFlag(0x10000000,uVar1);
          if (iVar2 == 0) {
            return 1;
          }
        }
      }
    }
    if (DAT_0094f614 == 0) {
      DAT_0094f614 = param_1;
      FUN_002c9334(param_1);
      return 2;
    }
  }
  return 1;
}
```
