# `Player_Camera_UpdateDualViewports` (0x0068E710)

## 1. Overview
- **Subsystem:** Player / Camera
- **Role:** Updates the dual 3DS viewports (primary 3D top screen and secondary bottom screen), invokes matrix generation via `Player_Camera_CalculateLookAtMatrix` (`0x0068DD20`), and synchronizes the global `CameraGame` singleton `DAT_0094F870`.
- **Address:** `0x0068E710`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int` / `PlayerCameraManager*`): Player Camera Manager instance:
  - `+0x14`: Primary 3D top-screen viewport context.
  - `+0xDC`: Secondary bottom-screen / sub-screen viewport context.
  - `+0x1A4`: Primary camera object pointer.
  - `+0x1A8`: Secondary camera object pointer (nullable).
  - `+0x1AC`: Transform buffer synchronized with `CameraGame`.
  - `+0x29C`: Primary 4x3 view matrix buffer.
  - `+0x2CC`: Secondary 4x3 view matrix buffer.

## 3. Algorithm
1. Calls virtual method `vtable[4]` on primary camera `piVar1` (`*(code**)(*piVar1 + 0x10)`).
2. Dispatches `Player_Camera_CalculateLookAtMatrix(param_1, piVar2, param_1 + 0x29C, piVar1, 1)` with curvature enabled (`param_5 = 1`).
3. Updates primary viewport via `vtable[2]` (`*(code**)(*piVar2 + 8)`).
4. If primary camera matches global singleton `DAT_0094F870`, calls `FUN_001A2090(DAT_0094F870, param_1 + 0x1AC)` to sync engine-wide camera transforms.
5. If secondary camera `*(param_1 + 0x1A8)` exists, repeats the process for secondary viewport `+0xDC` with curvature disabled (`param_5 = 0`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Player_Camera_UpdateDualViewports(int param_1)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)(param_1 + 0x14);
  piVar1 = *(int **)(param_1 + 0x1a4);
  (**(code **)(*piVar1 + 0x10))(piVar1);
  Player_Camera_CalculateLookAtMatrix(param_1,piVar2,param_1 + 0x29c,piVar1,1);
  (**(code **)(*piVar2 + 8))(piVar2);
  FUN_007457e0(piVar2,param_1 + 0x1ac);
  if (DAT_0094f870 == piVar1) {
    FUN_001a2090(DAT_0094f870,param_1 + 0x1ac);
  }
  piVar1 = *(int **)(param_1 + 0x1a8);
  if (piVar1 != (int *)0x0) {
    piVar2 = (int *)(param_1 + 0xdc);
    (**(code **)(*piVar1 + 0x10))(piVar1);
    Player_Camera_CalculateLookAtMatrix(param_1,piVar2,param_1 + 0x2cc,piVar1,0);
    (**(code **)(*piVar2 + 8))(piVar2);
    FUN_007457e0(piVar2,param_1 + 0x1ac);
    if (DAT_0094f870 == piVar1) {
      FUN_001a2090(DAT_0094f870,param_1 + 0x1ac);
    }
  }
  return 2;
}
```
