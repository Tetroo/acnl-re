# `Core_GameFramework_ProcFrame` (`0x0054C05C`)

- **Address:** `0x0054C05C` (`vtable +0x64` of `0x008ED6C8`, called in an infinite loop by `Core_GameFramework_StartMainLoop` `0x0054C454`)
- **Subsystem:** `Core`
- **Status:** `done`

## Summary
Executes a single frame of the game engine:
1. Acquires critical section (`DAT_00974324`) and locks active command buffer (`param_1[param_1[0x52] + 0x4a]`).
2. Runs logic/physics update (`vtable +0x6C` -> `Core_GameFramework_ProcCalc` `0x005494F0`).
3. Runs 3-pass rendering (`vtable +0x68` -> `Core_UlcdFramework_Vtbl26` `0x0024EC80`: Top-Left, Top-Right 3D, Bottom).
4. Synchronizes GPU draw (`vtable +0x78` -> `0x0024EA3C`), measures frame tick delta via `SVC 0x28`, and waits for VBlank (`vtable +0x7C` -> `0x0024EBD4`).
5. Flips the double command buffer (`param_1[0x52] = -iVar1 + 1`) and advances triple-buffer counter (`param_1[0x49] % 3`).

## Decompiled Implementation (`[TOOL]` Literal Ghidra Output)

```c
void Core_GameFramework_ProcFrame(int *param_1)

{
  int iVar1;
  uint uVar2;
  int extraout_r1;
  int iVar3;
  bool bVar4;
  
  FUN_00131a90(DAT_00974324);
  FUN_00121164(param_1[param_1[0x52] + 0x4a]);
  (**(code **)(*param_1 + 0x6c))(param_1);
  (**(code **)(*param_1 + 0x68))(param_1);
  (**(code **)(*param_1 + 0x78))(param_1);
  FUN_00131b00(DAT_00974324);
  if ((char)param_1[0x56] != '\0') {
    *(undefined1 *)(param_1 + 0x56) = 0;
  }
  software_interrupt(0x28);
  iVar1 = -param_1[0x2c];
  iVar3 = extraout_r1 - (param_1[0x2d] + (uint)(param_1[0x2c] != 0));
  param_1[0x2a] = iVar1;
  param_1[0x2b] = iVar3;
  software_interrupt(0x28);
  param_1[0x2c] = iVar1;
  param_1[0x2d] = iVar3;
  (**(code **)(*param_1 + 0x7c))(param_1);
  FUN_00131a90(DAT_00974324);
  if ((char)param_1[0x56] == '\0') {
    *(undefined1 *)(param_1 + 0x56) = 1;
  }
  FUN_00121164(param_1[param_1[0x52] + 0x4a]);
  FUN_007afc58();
  iVar1 = param_1[0x52];
  param_1[0x52] = -iVar1 + 1;
  FUN_00121164(param_1[-iVar1 + 0x4b]);
  iVar1 = param_1[0x49] + 1;
  param_1[0x49] = iVar1 % 3;
  FUN_00131b00(DAT_00974324,(iVar1 / 3) * -3,iVar1 * 0x55555556);
  uVar2 = (uint)*(byte *)(param_1 + 10);
  bVar4 = uVar2 == 1;
  if (bVar4) {
    uVar2 = param_1[0x53];
  }
  if (bVar4 && uVar2 == 2) {
    FUN_00124268();
    *(undefined1 *)(param_1 + 10) = 2;
  }
  if (param_1[0x53] < 3) {
    param_1[0x53] = param_1[0x53] + 1;
  }
  return;
}
```
