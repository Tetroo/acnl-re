# `HumanAnim_InitManagerAndLoadParamBin` (0x006E3DF4)

## 1. Overview
- **Subsystem:** Actor / Human Character Animation
- **Role:** Initializes the `HumanAnimManager` singleton, loads the animation parameter registry `"HumanAnim/AnimParam.bin"`, and loops across 14 animation bank slots to prepare the skeletal animation banks.
- **Address:** `0x006E3DF4`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `HumanAnimManager` singleton (`&DAT_00a13b5c`).
- `param_2` (`undefined4`): Resource loader context.
- `param_3` (`undefined4`): Memory heap pointer.
- **Return Value:** `1` on success, `0` on allocation/load failure.

## 3. Data Structures & Constants
- **`AnimParam.bin` Geometry:** Total file size 11,360 bytes.
  - Stride per animation: `0x12` (18 bytes).
  - Total animations: `0x276` = **630 discrete animations**.
- **Animation Banks:** 14 discrete banks (`uVar2 < 0xE`):
  - Bank 0: Fallback default
  - Banks 1..13: `AutoCamp`, `AutoCampOrIndoor`, `Barber`, `Cafe`, `Common`, `DJKK`, `DownTown`, `Fortune`, `Indoor`, `MinigameCommon`, `MinigameEscape`, `MinigamePuzzle`, `ResetCenter`, `ToolStage`.
- Unbinds and clears banks via `HumanAnim_UnbindBankAnimations(param_1, uVar2 & 0xFF)` (`0x006E4120`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 HumanAnim_InitManagerAndLoadParamBin(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  
  if ((*(int *)(param_1 + 0xe74) == 0) &&
     (iVar1 = FUN_00125b5c(param_1 + 0xe70,"HumanAnim/AnimParam.bin",param_2,4), iVar1 == 0)) {
    return 0;
  }
  if ((*(byte *)(param_1 + 0x35e2) & 1) == 0) {
    iVar1 = HumanAnim_LoadBankBcres(param_1,param_3,0);
    if (iVar1 == 0) {
      return 0;
    }
    uVar2 = 0;
    while (uVar2 = uVar2 + 1, uVar2 < 0xe) {
      while (uVar2 == 0) {
        uVar2 = 1;
      }
      HumanAnim_UnbindBankAnimations(param_1,uVar2 & 0xff);
    }
  }
  return 1;
}
```
