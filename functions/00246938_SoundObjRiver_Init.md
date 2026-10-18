# `SoundObjRiver_Init` (0x00246938)

## 1. Overview
- **Subsystem:** Audio / Environmental Positional Sound (`SoundObjRiver`)
- **Role:** Initializes the river acoustic emitter, allocating a dynamic audio stream handle from the audio manager `DAT_0094c540` and assigning category 7.
- **Address:** `0x00246938`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to `SoundObjRiver` instance (vtable slot 2).
- `param_2` (`undefined4`): Context reference parameter.
- `param_3` (`undefined4`): Mode descriptor parameter.
- **Return Value:** `void`.

## 3. Algorithm & Fields Initialized
- Verifies emitter is uninitialized (`*(char*)(param_1 + 0x34) == 0`) and manager is valid (`DAT_0094c540 != 0`).
- Allocates voice stream handle: `uVar1 = FUN_00246df8(DAT_0094c540, param_1)`.
- Offset `+0x44`: Stores voice stream handle.
- Offset `+0x48`: Resets state byte to `0`.
- Offset `+0x3C`: Sets category ID to `7` (continuous river environmental loop).
- Offset `+0x35`: Priority flag set to `1`.
- Offsets `+0x37`, `+0x39`: State flags cleared to `0`.
- Invokes base class initialization: `Core_SoundObjBase_Vtbl02(param_1, param_2, param_3)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjRiver_Init(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if ((*(char *)(param_1 + 0x34) == '\0') && (DAT_0094c540 != 0)) {
    uVar1 = FUN_00246df8(DAT_0094c540,param_1);
    *(undefined4 *)(param_1 + 0x44) = uVar1;
    *(undefined1 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x3c) = 7;
    *(undefined1 *)(param_1 + 0x35) = 1;
    *(undefined1 *)(param_1 + 0x37) = 0;
    *(undefined1 *)(param_1 + 0x39) = 0;
    Core_SoundObjBase_Vtbl02(param_1,param_2,param_3);
    return;
  }
  return;
}
```
