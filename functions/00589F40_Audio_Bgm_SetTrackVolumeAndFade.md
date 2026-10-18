# `Audio_Bgm_SetTrackVolumeAndFade` (0x00589F40)

## 1. Overview
- **Subsystem:** Audio / BGM Manager
- **Role:** Sets the target volume, fade slope, and duration (in frames) for an active BGM stream channel by traversing the audio track node linked list.
- **Address:** `0x00589F40`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base address of `SoundBgmMgr` audio manager instance.
- `param_2` (`uint`): Audio channel / track category ID.
- `param_3` (`uint`): Stream identifier index within category.
- `param_4` (`undefined4` / `float`): Target volume scalar.
- `param_5` (`undefined4` / `float`): Fade interpolation rate.
- `param_6` (`int`): Fade duration in frames (0 = immediate application).
- **Return Value:** `void`.

## 3. Algorithm & Node Memory Layout
1. Loads head of active track singly-linked list from `param_1 + 0x414`.
2. Traverses nodes via `puVar1 = (undefined4*)*puVar1`:
   - Offset `+0x04` (`*(byte*)(puVar1 + 1)`): Track category ID.
   - Offset `+0x08` (`puVar1[2]`): Stream index.
3. Upon matching both `param_2` and `param_3`:
   - Offset `+0x10` (`puVar1[4]`): Stores duration `param_6`.
   - Offset `+0x14` (`puVar1[5]`): Stores target volume `param_4`.
   - Offset `+0x18` (`puVar1[6]`): Stores fade rate `param_5`.
   - Offset `+0x1F` (`*(bool*)((int)puVar1 + 0x1F)`): Boolean flag `(param_6 == 0)` indicating instantaneous volume change.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Audio_Bgm_SetTrackVolumeAndFade
               (int param_1,uint param_2,uint param_3,undefined4 param_4,undefined4 param_5,
               int param_6)

{
  undefined4 *puVar1;
  uint uVar2;
  bool bVar3;
  
  puVar1 = *(undefined4 **)(param_1 + 0x414);
  while( true ) {
    if (puVar1 == (undefined4 *)0x0) {
      return;
    }
    uVar2 = (uint)*(byte *)(puVar1 + 1);
    bVar3 = uVar2 == param_2;
    if (param_2 < uVar2) break;
    if (bVar3) {
      uVar2 = puVar1[2];
    }
    if (bVar3 && uVar2 == param_3) {
      if (puVar1 == (undefined4 *)0x0) {
        return;
      }
      puVar1[5] = param_4;
      puVar1[6] = param_5;
      puVar1[4] = param_6;
      *(bool *)((int)puVar1 + 0x1f) = param_6 == 0;
      puVar1 = (undefined4 *)*puVar1;
    }
    else {
      puVar1 = (undefined4 *)*puVar1;
    }
  }
  return;
}
```
