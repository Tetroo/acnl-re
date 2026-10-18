# `Weather_BsShootingStarMgr_Update` (0x002C9AAC)

## 1. Overview
- **Subsystem:** Weather / Shooting Stars
- **Role:** Per-frame update loop for `BsShootingStarMgr`. Advances active shooting star lifetimes, triggers star particle emission (`0x196`, `0x197`) relative to camera coordinates with cylinder world curvature, and cleans up expired star emitters.
- **Address:** `0x002C9AAC`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsShootingStarMgr` instance.
- **Return Value:** `2` (Continue active state).

## 3. Algorithm & Behavior
1. **Schedule Check & Spawning:**
   - Calls [`Weather_CheckMeteorShowerActiveHours`](../functions/0062F4F4_Weather_CheckMeteorShowerActiveHours.md) (`0x0062F4F4`).
   - If active (`== 1`), verifies cached hour/minute and regenerates minute map via [`Weather_BsShootingStarMgr_GenerateMinuteSchedule`](../functions/002C9334_Weather_BsShootingStarMgr_GenerateMinuteSchedule.md) on hour transitions.
   - If current minute entry in `minute_star_map` (`+0x198`) is non-zero, clears flag and calls [`Weather_BsShootingStarMgr_SpawnStar`](../functions/002C9488_Weather_BsShootingStarMgr_SpawnStar.md).
2. **4 Slots Lifetime Tick (`iVar1 = 0..3`):**
   - Decrements remaining frames: `*(int*)(param_1 + iVar1 * 4 + 0x210) -= 1`.
   - When entering visible trajectory (`timer == DAT_0094F62C - DAT_0094F630`):
     - Computes world position relative to camera focal center:
       $$\mathbf{P}_{\text{world}} = \mathbf{P}_{\text{star\_offset}} + \mathbf{P}_{\text{cam\_center}}$$
     - Applies world cylindrical curvature: `World_ApplyCylinderCurvatureFixedCamera(&curved_pos, &world_pos)`.
     - Builds orientation rotation matrix: `Math_Matrix4x3_RotateX(&mat, rot_angle)`.
     - Spawns particle systems `0x196` and `0x197` via `FUN_00207768`.
   - When timer expires (`timer == 0`): releases all 4 particle channels via `FUN_002E5AF0`.
3. **Transform Updates:**
   - For all active stars, dispatches continuous directional matrix updates via [`Weather_BsShootingStarMgr_UpdateStarMatrix`](0x002C965C).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Weather_BsShootingStarMgr_Update(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  float local_84;
  float local_80;
  float local_7c;
  float local_78;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 uStack_48;
  undefined4 local_44;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  iVar1 = Weather_CheckMeteorShowerActiveHours();
  if (iVar1 == 1) {
    iVar1 = GetTimeSingletonPrimary();
    if ((*(char *)(param_1 + 0x1db) != *(char *)(iVar1 + 7)) ||
       (iVar1 = GetTimeSingletonPrimary(), *(char *)(param_1 + 0x1dc) != *(char *)(iVar1 + 8))) {
      Weather_BsShootingStarMgr_GenerateMinuteSchedule(param_1);
    }
    iVar1 = GetTimeSingletonPrimary();
    iVar1 = *(char *)(iVar1 + 9) + param_1;
    if (*(char *)(iVar1 + 0x198) != '\0') {
      *(undefined1 *)(iVar1 + 0x198) = 0;
      Weather_BsShootingStarMgr_SpawnStar(param_1);
    }
  }
  iVar1 = 0;
  do {
    iVar4 = param_1 + iVar1 * 4;
    iVar2 = *(int *)(iVar4 + 0x210);
    if (0 < iVar2) {
      iVar2 = iVar2 + -1;
      *(int *)(iVar4 + 0x210) = iVar2;
      if (iVar2 == DAT_0094f62c - DAT_0094f630) {
        if (DAT_0094ddd8 != 0) {
          iVar2 = param_1 + iVar1 * 0xc;
          iVar4 = *(int *)(DAT_0094ddd8 + 0x1a4);
          local_84 = *(float *)(iVar2 + 0x1e0) + *(float *)(iVar4 + 0x24);
          local_80 = *(float *)(iVar2 + 0x1e4) + *(float *)(iVar4 + 0x28);
          local_7c = *(float *)(iVar2 + 0x1e8) + *(float *)(iVar4 + 0x2c);
          uVar3 = World_ApplyCylinderCurvatureFixedCamera(&local_3c,&local_84);
          local_70 = 0x3f800000;
          local_6c = 0;
          local_68 = 0;
          local_60 = 0;
          uStack_5c = 0x3f800000;
          local_58 = 0;
          local_50 = 0;
          local_4c = 0;
          uStack_48 = 0x3f800000;
          local_64 = local_3c;
          local_54 = local_38;
          local_44 = local_34;
          Math_Matrix4x3_RotateX(&local_70,uVar3);
          iVar4 = param_1 + iVar1 * 0x18;
          iVar2 = FUN_00207768(iVar4 + 0x14,0x196,&local_70,2);
          if (iVar2 != 0) {
            FUN_00207768(iVar4 + 0x74,0x197,&local_70,2);
          }
        }
      }
      else if (iVar2 == 0) {
        iVar4 = param_1 + iVar1 * 0x18;
        iVar2 = FUN_0071f7f0(iVar4 + 0x14);
        if (iVar2 != 0) {
          FUN_002e5af0(iVar4 + 0x14);
        }
        iVar2 = FUN_0071f7f0(iVar4 + 0x74);
        if (iVar2 != 0) {
          FUN_002e5af0(iVar4 + 0x74);
        }
        iVar2 = FUN_0071f7f0(iVar4 + 0xd4);
        if (iVar2 != 0) {
          FUN_002e5af0(iVar4 + 0xd4);
        }
        iVar2 = FUN_0071f7f0(iVar4 + 0x134);
        if (iVar2 != 0) {
          FUN_002e5af0(iVar4 + 0x134);
        }
      }
    }
    iVar4 = param_1 + iVar1 * 0x18;
    iVar2 = FUN_0071f7f0(iVar4 + 0x14);
    if (((iVar2 != 0) || (iVar2 = FUN_0071f7f0(iVar4 + 0x74), iVar2 != 0)) ||
       ((iVar2 = FUN_0071f7f0(iVar4 + 0xd4), iVar2 != 0 ||
        (iVar2 = FUN_0071f7f0(iVar4 + 0x134), iVar2 != 0)))) {
      Weather_BsShootingStarMgr_UpdateStarMatrix(param_1,iVar1);
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  return 2;
}
```
