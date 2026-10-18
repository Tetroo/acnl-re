# `SoundObjRiver_UpdatePositionAndPanning` (0x002469C8)

## 1. Overview
- **Subsystem:** Audio / Environmental Positional Sound (`SoundObjRiver`)
- **Role:** Updates the 3D world position and stereo panning of the continuous river babbling sound. Evaluates distance to camera and culls sound if $> 300.0\text{f}$. Dynamically tracks and interpolates the nearest orthogonal river coordinate along the river spline.
- **Address:** `0x002469C8`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to `SoundObjRiver` instance (vtable slot 4).
- `param_2` (`undefined4`): Audio frame context / delta time.
- `param_3` (`float*`): 3D vector `[X, Y, Z]` of listener relative position.
- **Return Value:** `void`.

## 3. Algorithm & Spatial Math
1. Distance Culling:
   - Evaluates absolute coordinates against `0x43960000` ($300.0\text{f}$ in IEEE 754):
     $$\text{If } |X| > 300.0\text{f} \text{ or } |Y + Y_{\text{offset}}| > 300.0\text{f} \implies \text{Cull and return}$$
   - Sets active flag `*(char*)(param_1 + 0x12) = 1` if within $300.0\text{f}$.
2. Coordinate Interpolation:
   - When mode `cVar2 == 3`, interpolates position along river spline via `FUN_006b3af0` across X, Y, Z coordinates into temporary vector `local_28`.
3. Panning Dispatch:
   - Forwards interpolated 3D position vector to base class handler `Core_SoundObjBase_Vtbl04(param_1, param_2, &local_28)`.
   - Dispatches voice volume/pan update through virtual method at `param_1[0] + 0x14`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjRiver_UpdatePositionAndPanning(int *param_1,undefined4 param_2,float *param_3)

{
  int iVar1;
  char cVar2;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  
  if ((((char)param_1[0xd] == '\0') ||
      (*(undefined1 *)(param_1 + 0x12) = 0, 0x43960000 < (int)ABS(*param_3))) ||
     (0x43960000 < (int)ABS(param_3[1] + *(float *)(&DAT_0094c0f0 + param_1[0xf] * 0x1c)))) {
    return;
  }
  *(undefined1 *)(param_1 + 0x12) = 1;
  cVar2 = *(char *)(DAT_0094c080 + 0xd11);
  if (cVar2 == '\0') {
    Core_SoundObjBase_Vtbl04(param_1,param_2,param_3);
    if (*(char *)((int)param_1 + 0x49) != '\0') {
      *(undefined1 *)((int)param_1 + 0x49) = 0;
    }
    goto LAB_00246b68;
  }
  if (cVar2 == '\x01' || cVar2 == '\x02') {
    if (*(char *)((int)param_1 + 0x49) == '\0') {
      param_1[0x13] = (int)*param_3;
      param_1[0x14] = (int)param_3[1];
      param_1[0x15] = (int)param_3[2];
      *(undefined1 *)((int)param_1 + 0x49) = 1;
      Core_SoundObjBase_Vtbl04(param_1,param_2,param_3);
      goto LAB_00246b68;
    }
  }
  else {
    if (cVar2 != '\x03') goto LAB_00246b68;
    iVar1 = *(int *)(DAT_0094c080 + 0xd18) / 2;
    if (*(int *)(DAT_0094c080 + 0xd14) < iVar1) {
      local_28 = FUN_006b3af0(param_1[0x13],*param_3,iVar1,*(int *)(DAT_0094c080 + 0xd18),0);
      local_24 = FUN_006b3af0(param_1[0x14],param_3[1],iVar1,*(undefined4 *)(DAT_0094c080 + 0xd18),0
                             );
      local_20 = FUN_006b3af0(param_1[0x15],param_3[2],iVar1,*(undefined4 *)(DAT_0094c080 + 0xd18),0
                             );
      Core_SoundObjBase_Vtbl04(param_1,param_2,&local_28);
      goto LAB_00246b68;
    }
  }
  Core_SoundObjBase_Vtbl04(param_1,param_2,param_1 + 0x13);
LAB_00246b68:
  (**(code **)(*param_1 + 0x14))(param_1);
  return;
}
```
