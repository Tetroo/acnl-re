# `SoundObjRiver_StopAndRelease` (0x00246B94)

## 1. Overview
- **Subsystem:** Audio / Environmental Positional Sound (`SoundObjRiver`)
- **Role:** Halts the continuous river audio playback stream, frees the allocated stream voice handle at offset `+0x44`, and invokes base class teardown.
- **Address:** `0x00246B94`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to `SoundObjRiver` instance (vtable slot 3).
- **Return Value:** `void`.

## 3. Algorithm
1. Verifies emitter was active: `*(char*)(param_1 + 0x34) != 0`.
2. Checks if allocated stream handle is valid: `*(int*)(param_1 + 0x44) != -1` and audio manager `DAT_0094c540 != 0`.
3. Calls hardware stream release: `FUN_00246f38()`.
4. Invokes base class cleanup: `Core_SoundObjBase_Vtbl03(param_1)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjRiver_StopAndRelease(int param_1)

{
  if (*(char *)(param_1 + 0x34) != '\0') {
    if ((*(int *)(param_1 + 0x44) != -1) && (DAT_0094c540 != 0)) {
      FUN_00246f38();
    }
    Core_SoundObjBase_Vtbl03(param_1);
    return;
  }
  return;
}
```
