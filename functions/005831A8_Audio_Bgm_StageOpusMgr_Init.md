# `Audio_Bgm_StageOpusMgr_Init` (0x005831A8)

## 1. Overview
- **Subsystem:** Audio / Stage BGM Manager (`StageOpusMgr`)
- **Role:** Initializes the `StageOpusMgr` singleton, queries ambient weather conditions, and registers the audio stream playback thread with a 1024-byte (`0x400`) buffer pool.
- **Address:** `0x005831A8`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined4`): Memory heap context descriptor.
- **Return Value:** `void`.

## 3. Algorithm & Initialization Steps
1. Queries ambient audio parameters:
   - `DAT_0094d4a4 = FUN_005886d0()`
   - `DAT_0094d4a5 = FUN_005886f0()`
2. Checks event BGM override condition:
   - Evaluates state flags `(0x3B, 0x2D, 0)` via `FUN_005884d8`.
   - If active, checks time singleton `GetTimeSingletonPrimary()` and evaluates override byte `DAT_0094d4a6`.
3. Registers thread and buffers:
   - Sets name string: `"StageOpusMgr"`.
   - Dispatches thread registration: `FUN_003175c8(param_1, 0x400, uVar3, &local_18, 1, 0)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Audio_Bgm_StageOpusMgr_Init(undefined4 param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *local_18;
  char *local_14;
  
  DAT_0094d4a4 = FUN_005886d0();
  DAT_0094d4a5 = FUN_005886f0();
  iVar2 = FUN_005884d8(0x3b,0x2d,0);
  uVar1 = 0;
  if (iVar2 != 0) {
    iVar2 = FUN_0031895c();
    if (iVar2 == 7) {
      uVar3 = GetTimeSingletonPrimary();
      iVar2 = FUN_00309ca8(7,uVar3);
      if (iVar2 != 0) {
        uVar1 = 0;
        goto LAB_00583210;
      }
    }
    uVar1 = 1;
  }
LAB_00583210:
  DAT_0094d4a6 = uVar1;
  DAT_0094d4a7 = 0;
  DAT_0094d4a8 = 0;
  local_14 = "StageOpusMgr";
  local_18 = &DAT_00903678;
  uVar3 = FUN_00304638(DAT_00974338);
  FUN_003175c8(param_1,0x400,uVar3,&local_18,1,0);
  return;
}
```
