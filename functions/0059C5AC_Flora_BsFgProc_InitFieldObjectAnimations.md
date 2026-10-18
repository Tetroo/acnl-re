# `Flora_BsFgProc_InitFieldObjectAnimations` (0x0059C5AC)

## 1. Overview
- **Subsystem:** Town / Flora & Field Objects
- **Role:** Loads `"Fg/Bcres/FgObjAnim.bcres"` and registers outside flora/tree animation coordinators (`setting_t_outside`, `shakeL_wait`, `setting_t_outside_2`).
- **Address:** `0x0059C5AC`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsFgProc` process instance.
- **Return Value:** State transition code (`2` on success, `3` on wait/busy).

## 3. Algorithm & Behavior
1. Validates core state flags via `Core_CheckStateFlag(8, state)` and `Core_CheckStateFlag(4, state)`.
2. Inspects initialization state at `*(char *)(param_1 + 0x45b8)`:
   - State 7 (`'\a'`):
     - Loads `"Fg/Bcres/FgObjAnim.bcres"` with 128-byte (`0x80`) alignment via `FUN_00317708`.
     - Allocates animation buffers `0x30000`, `0x30000`, `0x20000` via `FUN_004e9dfc`.
     - Advances state to 8.
   - State 8: Advances to 9, returns 3.
   - State 9: Relocates animation resources via `FUN_00178da0`, advances to 10.
3. Clears 100 object slot structures at `+0x321c` and 100 slots at `+0x33ac`.
4. Binds outside object animation settings `setting_t_outside` (`0x0090d227`) and `setting_t_outside_2` (`0x0090ce2c`) from table `DAT_0094de9c`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Flora_BsFgProc_InitFieldObjectAnimations(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar6;
  int iVar8;
  uint uVar7;
  undefined *local_50;
  char *local_4c;
  int local_44;
  
  DAT_0094de60 = 0;
  uVar2 = Core_GetStateIndex();
  DAT_0094de4e = Core_CheckStateFlag(8,uVar2);
  uVar2 = Core_GetStateIndex();
  DAT_0094de4f = Core_CheckStateFlag(4,uVar2);
  Flora_BsFgProc_SetupResources(param_1);
  iVar3 = FUN_005990c8(param_1);
  if (iVar3 == 0) {
    return 3;
  }
  iVar3 = FUN_0059969c(param_1);
  if (iVar3 == 0) {
    return 3;
  }
  pcVar6 = (char *)(param_1 + 0x45b8);
  cVar1 = *pcVar6;
  if (cVar1 == '\a') {
    if (DAT_0094de4f == '\0') goto LAB_0059c728;
    local_4c = "Fg/Bcres/FgObjAnim.bcres";
    local_50 = &DAT_00903678;
    iVar3 = FUN_00317708(param_1 + 0x23c,&local_50,*(undefined4 *)(param_1 + 0x20),0x80);
    if (iVar3 == 0) {
      return 3;
    }
    FUN_004e9dfc(param_1 + 0x23c,0x30000,0x30000,0x20000);
    uVar2 = FUN_00593de4();
    FUN_00317740(param_1 + 0x23c,param_1 + 0x14,uVar2,1);
    cVar1 = '\b';
  }
  else {
    if (cVar1 == '\b') {
      *pcVar6 = '\t';
      return 3;
    }
    if (cVar1 != '\t') goto LAB_0059c728;
    FUN_00178da0(param_1 + 0x23c,*(undefined4 *)(param_1 + 0x20));
    cVar1 = '\n';
  }
  *pcVar6 = cVar1;
LAB_0059c728:
  local_44 = param_1 + 0x45c;
  DAT_0094de60 = param_1;
  *(undefined1 *)(param_1 + 0x3218) = 0;
  if (DAT_0094de4f != '\0') {
    uVar7 = 0;
    do {
      iVar3 = 0;
      if (DAT_0094de60 != 0) {
        iVar3 = FUN_004a5c10(DAT_0094de60 + 0x13c,(&DAT_0094de9c)[uVar7]);
      }
      if (iVar3 == 0) break;
      iVar8 = param_1 + uVar7 * 0xc + 0x4590;
      local_50 = (undefined *)0x1;
      FUN_004f0218(iVar8,iVar3,param_1 + 0x14,param_1 + 0x14,0,1);
      uVar2 = FUN_004f0380(iVar8);
      *(undefined4 *)(param_1 + uVar7 * 4 + 0x45a8) = uVar2;
      uVar7 = uVar7 + 1;
    } while (uVar7 < 2);
  }
  return 2;
}
```
