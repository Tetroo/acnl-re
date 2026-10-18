# `SoundObjFall_Init` (0x0020AFE0)

## 1. Overview
- **Subsystem:** Audio / Environmental Positional Sound (`SoundObjFall`)
- **Role:** Initializes the waterfall acoustic emitter, assigning the waterfall audio sample ID `0x01000786`, setting category slot 5, and activating spatial tracking.
- **Address:** `0x0020AFE0`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to `SoundObjFall` instance.
- **Return Value:** `void`.

## 3. Algorithm & Fields Initialized
- Offset `+0x3C`: Audio category ID set to `5` (environmental water/ambient stream).
- Offset `+0x35`: Priority flag set to `1`.
- Offset `+0x37`: Secondary flag cleared to `0`.
- If `*(char*)(param_1 + 0x34) == 0` (uninitialized emitter):
  - Offset `+0x39`: State flag cleared to `0`.
  - Invokes base class setup: `Core_SoundObjBase_Vtbl02(param_1)`.
  - Offset `+0x5C`: Assigns hardcoded waterfall audio cue ID `0x01000786`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjFall_Init(int param_1)

{
  *(undefined4 *)(param_1 + 0x3c) = 5;
  *(undefined1 *)(param_1 + 0x35) = 1;
  *(undefined1 *)(param_1 + 0x37) = 0;
  if (*(char *)(param_1 + 0x34) == '\0') {
    *(undefined1 *)(param_1 + 0x39) = 0;
    Core_SoundObjBase_Vtbl02(param_1);
    *(undefined4 *)(param_1 + 0x5c) = 0x1000786;
  }
  return;
}
```
