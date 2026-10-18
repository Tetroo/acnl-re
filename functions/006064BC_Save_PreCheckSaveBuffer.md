# `Save_PreCheckSaveBuffer` (0x006064BC)

## 1. Overview
- **Subsystem:** Save / Archive Validation
- **Role:** Pre-flight assertion and size validator called before granting access to the active savefile buffer. Strictly enforces that the mounted archive size equals `563,968` bytes (`0x89B00` = exact size of `garden_plus.dat`).
- **Address:** `0x006064BC`
- **Status:** `done`

## 2. Arguments
- None (queries global filesystem archive status via internal helpers).
- **Return Value:** `undefined4` (`uint32_t`): `1` if save archive is mounted, ready, and size is exactly `0x89B00` bytes; `0` otherwise.

## 3. Algorithm & Exact Size Constraint
1. Checks if save archive is mounted: `iVar1 = FUN_001b85d8()`. If `0`, returns `0`.
2. Checks archive busy/error status: `iVar1 = FUN_001b98f8()`. If non-zero, returns `0`.
3. Validates file size:
   `iVar1 = FUN_001b98e8()` (returns file size in bytes).
   $$\text{Valid} \iff \text{size} == \text{0x89B00} \ (563,968 \text{ bytes})$$
   Returns `1` if exact match, else returns `0`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Save_PreCheckSaveBuffer(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_001b85d8();
  if (((iVar1 == 0) || (iVar1 = FUN_001b98f8(), iVar1 != 0)) ||
     (iVar1 = FUN_001b98e8(), iVar1 != 0x89b00)) {
    uVar2 = 0;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}
```
