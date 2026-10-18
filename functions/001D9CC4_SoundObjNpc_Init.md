# `SoundObjNpc_Init` (0x001D9CC4)

## 1. Overview
- **Subsystem:** Audio / Animalese Speech Synthesis (`SoundObjNpc`)
- **Role:** Binds an NPC character's spatial voice emitter to its actor transform, initializes the phonetic audio playback state at offset `+0x74`, and invokes base audio emitter initialization.
- **Address:** `0x001D9CC4`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to `SoundObjNpc` instance.
- `param_2` (`undefined4`): Context reference parameter.
- `param_3` (`undefined4`): Mode descriptor parameter.
- **Return Value:** `void`.

## 3. Algorithm
1. Checks uninitialized state: `*(char*)(param_1 + 0x34) == 0`.
2. Initializes phonetic speech synthesizer state buffer at `param_1 + 0x74` via `FUN_002a5fac(param_1 + 0x74, param_1)`.
3. Invokes base class setup: `Core_SoundObjBase_Vtbl02(param_1, param_2, param_3)`.
4. Stores self-reference backpointer: `*(int*)(param_1 + 0x90) = param_1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjNpc_Init(int param_1,undefined4 param_2,undefined4 param_3)

{
  if (*(char *)(param_1 + 0x34) == '\0') {
    FUN_002a5fac(param_1 + 0x74,param_1);
    Core_SoundObjBase_Vtbl02(param_1,param_2,param_3);
    *(int *)(param_1 + 0x90) = param_1;
  }
  return;
}
```
