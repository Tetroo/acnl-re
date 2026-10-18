# `Camera_CameraGame_Destructor` (0x001A772C)

## 1. Overview
- **Subsystem:** Camera
- **Role:** Destructor for the primary gameplay camera class `CameraGame` (mangled RTTI symbol `10CameraGame`, vtable `0x008E9F98`). Restores vtable pointer and unregisters global singleton `DAT_0094F870`.
- **Address:** `0x001A772C`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined4*` / `CameraGame*`): Instance pointer.

## 3. Algorithm
1. Sets object vtable: `*param_1 = &PTR_LAB_008e9f98`.
2. Clears engine global camera singleton: `DAT_0094f870 = 0`.
3. Invokes sub-object cleanup via `FUN_00824b1c(param_1 + 0x28)` and `FUN_002ffa6c`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Camera_CameraGame_Destructor(undefined4 *param_1)

{
  int iVar1;
  
  *param_1 = &PTR_LAB_008e9f98;
  DAT_0094f870 = 0;
  iVar1 = FUN_00824b1c(param_1 + 0x28);
  FUN_002ffa6c(iVar1 + -0xa0);
  return;
}
```
