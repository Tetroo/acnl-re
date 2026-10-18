# `SoundObjFall_Update` (0x0020B0FC)

## 1. Overview
- **Subsystem:** Audio / Environmental Positional Sound (`SoundObjFall`)
- **Role:** Updates the 3D world positioning, distance attenuation, and stereo panning for the roaring sound of waterfalls (`SFX ID 0x01000786`).
- **Address:** `0x0020B0FC`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to `SoundObjFall` instance.
- `param_2` (`undefined4`): Audio frame context / delta time.
- `param_3` (`float*`): 3D vector `[X, Y, Z]` of listener relative position.
- **Return Value:** `void`.

## 3. Algorithm & Attenuation Mechanics
1. Activity and channel validation:
   - Verifies active flag `*(char*)(param_1 + 0x34) != 0` and channel handle `*(int*)(param_1 + 0x5C) != -1`.
2. Distance Culling:
   - Queries maximum audible distance threshold from table `DAT_0094c0dc + stride * 0x1C`.
   - Compares relative listener offsets $|X|$ and $|Y + Y_{\text{offset}}|$ against threshold.
   - If listener exceeds threshold, skips playback calculation.
3. Spline Smoothing:
   - In transition mode `cVar1 == 3`, interpolates listener coordinates via `FUN_006b3af0` into smoothed 3D vector `local_28`.
4. Panning and Volume Dispatch:
   - Updates 3D listener frame via `FUN_0081f0b0`.
   - Dispatches hardware DSP attenuation via `FUN_0081ee6c(param_1, channel_handle)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjFall_Update(int param_1,undefined4 param_2,float *param_3)

{
  char cVar1;
  int iVar2;
  bool bVar3;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  bVar3 = *(char *)(param_1 + 0x34) == '\0';
  iVar2 = 0;
  if (!bVar3) {
    iVar2 = *(int *)(param_1 + 0x5c);
  }
  if (bVar3 || iVar2 == -1) {
    return;
  }
  iVar2 = *(int *)(param_1 + 0x3c) * 0x1c;
  if (*(float *)(&DAT_0094c0dc + iVar2) < ABS(*param_3)) {
    return;
  }
  if (*(float *)(&DAT_0094c0dc + iVar2) < ABS(param_3[1] + *(float *)(&DAT_0094c0f0 + iVar2))) {
    return;
  }
  cVar1 = *(char *)(DAT_0094c080 + 0xd11);
  if (cVar1 == '\0') {
    FUN_0081f0b0(param_1,param_2);
    if (*(char *)(param_1 + 0x60) != '\0') {
      *(undefined1 *)(param_1 + 0x60) = 0;
    }
    goto LAB_0020b28c;
  }
  if (cVar1 == '\x01' || cVar1 == '\x02') {
    if (*(char *)(param_1 + 0x60) == '\0') {
      *(float *)(param_1 + 100) = *param_3;
      *(float *)(param_1 + 0x68) = param_3[1];
      *(float *)(param_1 + 0x6c) = param_3[2];
      *(undefined1 *)(param_1 + 0x60) = 1;
      FUN_0081f0b0(param_1,param_2);
      goto LAB_0020b28c;
    }
  }
  else {
    if (cVar1 != '\x03') goto LAB_0020b28c;
    iVar2 = *(int *)(DAT_0094c080 + 0xd18) / 2;
    if (*(int *)(DAT_0094c080 + 0xd14) < iVar2) {
      local_28 = FUN_006b3af0(*(undefined4 *)(param_1 + 100),iVar2,*(int *)(DAT_0094c080 + 0xd18),0)
      ;
      local_24 = FUN_006b3af0(*(undefined4 *)(param_1 + 0x68),param_3[1],iVar2,
                              *(undefined4 *)(DAT_0094c080 + 0xd18),0);
      local_20 = FUN_006b3af0(*(undefined4 *)(param_1 + 0x6c),param_3[2],iVar2,
                              *(undefined4 *)(DAT_0094c080 + 0xd18),0);
      FUN_0081f0b0(param_1,param_2,&local_28);
      goto LAB_0020b28c;
    }
  }
  FUN_0081f0b0(param_1,param_2,param_1 + 100);
LAB_0020b28c:
  FUN_0081ee6c(param_1,*(undefined4 *)(param_1 + 0x5c));
  return;
}
```
