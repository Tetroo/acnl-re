# `Weather_BsShootingStarMgr_GenerateMinuteSchedule` (0x002C9334)

## 1. Overview
- **Subsystem:** Weather / Shooting Stars
- **Role:** Generates the 60-byte minute shooting star spawn schedule bitmap at `offset +0x198` when active hours are detected and caches the current hour timestamp.
- **Address:** `0x002C9334`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsShootingStarMgr` instance (`DAT_0094F614`).
- **Return Value:** `void`

## 3. Algorithm & Behavior
1. **Buffer Clearance:**
   - Clears 15 contiguous 32-bit words (60 bytes, one per minute `0..59`) starting at `param_1 + 0x198` through `0x1D0`.
2. **Active Window Evaluation:**
   - Calls [`Weather_CheckMeteorShowerActiveHours`](../functions/0062F4F4_Weather_CheckMeteorShowerActiveHours.md) (`0x0062F4F4`).
   - If active (`== 1`):
     - Shifts time by -6 hours via `DateOffsetCalculator(&local_34, 0, 0xFFFFFFFA, 0, 0)`.
     - Queries base save buffer pointer `Save_GetSaveBufferPointer()`.
3. **Timestamp Caching:**
   - Caches current RTC timestamp into fields `+0x1D4`, `+0x1D8`, `+0x1DC` to track hourly boundaries.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Weather_BsShootingStarMgr_GenerateMinuteSchedule(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  
  *(undefined4 *)(param_1 + 0x198) = 0;
  *(undefined4 *)(param_1 + 0x19c) = 0;
  *(undefined4 *)(param_1 + 0x1a0) = 0;
  *(undefined4 *)(param_1 + 0x1a4) = 0;
  *(undefined4 *)(param_1 + 0x1a8) = 0;
  *(undefined4 *)(param_1 + 0x1ac) = 0;
  *(undefined4 *)(param_1 + 0x1b0) = 0;
  *(undefined4 *)(param_1 + 0x1b4) = 0;
  *(undefined4 *)(param_1 + 0x1b8) = 0;
  *(undefined4 *)(param_1 + 0x1bc) = 0;
  *(undefined4 *)(param_1 + 0x1c0) = 0;
  *(undefined4 *)(param_1 + 0x1c4) = 0;
  *(undefined4 *)(param_1 + 0x1c8) = 0;
  *(undefined4 *)(param_1 + 0x1cc) = 0;
  *(undefined4 *)(param_1 + 0x1d0) = 0;
  iVar1 = Weather_CheckMeteorShowerActiveHours();
  if (iVar1 == 1) {
    puVar2 = (undefined4 *)GetTimeSingletonPrimary();
    local_34 = *puVar2;
    uStack_30 = puVar2[1];
    local_2c = puVar2[2];
    DateOffsetCalculator(&local_34,0,0xfffffffa,0,0);
    Save_GetSaveBufferPointer();
    return;
  }
  puVar2 = (undefined4 *)GetTimeSingletonPrimary();
  uVar3 = *puVar2;
  uVar4 = puVar2[1];
  *(undefined4 *)(param_1 + 0x1dc) = puVar2[2];
  *(undefined4 *)(param_1 + 0x1d4) = uVar3;
  *(undefined4 *)(param_1 + 0x1d8) = uVar4;
  return;
}
```
