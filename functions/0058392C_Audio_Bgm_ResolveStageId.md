# `Audio_Bgm_ResolveStageId` (0x0058392C)

## 1. Overview
- **Subsystem:** Audio / BGM Manager
- **Role:** Resolves the appropriate Stage BGM ID from the current player location, scene flags, and special event states.
- **Address:** `0x0058392C`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base address of `SoundBgmMgr` context.
- `param_2` (`int`): Current room/scene location identifier.
- **Return Value:** `undefined4` (`uint32_t`): Resolved Stage BGM identifier.

## 3. Algorithm & Location ID Mapping Table
1. Minigame / Special Check: `FUN_00583198() != 0` $\implies$ returns `0x33`.
2. Prologue Check: `FUN_00583104(0) != 0` $\implies$ returns `0x1E` (Rover train / intro prologue).
3. Island Check: `Core_CheckStateFlag(0xA0016, param_2) != 0` $\implies$ returns `0x28` (Tortimer Island).
4. Ceremony Check: `*(ushort*)(param_1 + 0x0E) & 0x40` $\implies$ returns `0x2F` (PWP completion / ceremony).
5. Town Outdoor Check: `Core_CheckStateFlag(0x80000, param_2)` or `Core_CheckStateFlag(0x100000, param_2)` $\implies$ returns `3` (Main Town hourly outdoor themes).
6. Specific Locations:
   - Location `0xA5` (165) $\implies$ returns `0x38` (Club LOL / DJ KK).
   - Locations `0x5D`, `0x99`, `0x9B` $\implies$ returns `0x21` (Train station, train carriage).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Audio_Bgm_ResolveStageId(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00583198();
  if (iVar1 == 0) {
    iVar1 = FUN_00583104(0);
    if (iVar1 == 0) {
      iVar1 = Core_CheckStateFlag(0xa0016,param_2);
      if (iVar1 == 0) {
        if ((*(ushort *)(param_1 + 0xe) & 0x40) == 0) {
          iVar1 = Core_CheckStateFlag(0x80000,param_2);
          if ((iVar1 == 0) && (iVar1 = Core_CheckStateFlag(0x100000,param_2), iVar1 == 0)) {
            if (param_2 == 0xa5) {
              return 0x38;
            }
            uVar2 = 0;
            if ((param_2 == 0x5d || param_2 == 0x99) || param_2 == 0x9b) {
              uVar2 = 0x21;
            }
            if ((param_2 != 0x5d && param_2 != 0x99) && param_2 != 0x9b) {
              uVar2 = FUN_002fb894(uVar2);
              return uVar2;
            }
          }
          else {
            uVar2 = 3;
          }
        }
        else {
          uVar2 = 0x2f;
        }
      }
      else {
        uVar2 = 0x28;
      }
    }
    else {
      uVar2 = 0x1e;
    }
  }
  else {
    uVar2 = 0x33;
  }
  return uVar2;
}
```
