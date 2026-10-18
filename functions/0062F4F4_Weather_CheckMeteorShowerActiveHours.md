# `Weather_CheckMeteorShowerActiveHours` (0x0062F4F4)

## 1. Overview
- **Subsystem:** Weather / Meteor Showers & Skybox
- **Role:** Enforces astronomical time window constraints and atmospheric sky conditions for meteor shower shooting star activity (active between 19:00 and 04:00 under Clear Sky).
- **Address:** `0x0062F4F4`
- **Status:** `done`

## 2. Arguments & Return Value
- `void`
- **Return Value:**
  - `0`: Inactive (Before 19:00 / Daytime).
  - `1`: Active meteor shower window (19:00..04:00).
  - `2`: Window ended (Past 04:00).
  - `3`: Ineligible weather / indoor state (Overcast, rain, snow).

## 3. Algorithm & Behavior
1. **Sky Condition Check:**
   - Evaluates active weather index: must equal `0` (Clear Sky / Fine).
   - If non-zero (clouds, rain, or snow present), shooting stars cannot appear; returns `3`.
2. **Astronomical Window Calculation:**
   - Normalizes current calendar date: `NormalizeDate(&local_18)`.
   - Sets evening threshold to **19:00** (`0x13`): `FUN_0056bd3c(&local_18, 0x13)`.
   - Compares with current time via `FUN_0056af44`:
     - If current time < 19:00 (`extraout_r1 < 0`), returns `0` (Pre-event).
   - Extends threshold by **9 hours** ($19 + 9 = 28$, i.e. 04:00 AM next morning): `FUN_0056bc90(&local_18, 9)`.
   - Compares with current time:
     - If current time < 04:00 (`extraout_r1_00 < 0`), returns `1` (Active Window!).
     - Else returns `2` (Window expired).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Weather_CheckMeteorShowerActiveHours(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int extraout_r1;
  int extraout_r1_00;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 local_10;
  
  iVar1 = FUN_0056b13c();
  if (iVar1 == 0) {
    uVar2 = GetTimeSingletonPrimary();
    uVar3 = Core_GetStateIndex();
    iVar1 = Core_CheckStateFlag(0x20000,uVar3);
    if (iVar1 == 0) {
      iVar1 = ResolveWeatherPeriodIndex(uVar2);
    }
    else {
      iVar1 = Weather_ResolveIslandWeatherWeekIndex();
    }
    if (iVar1 == 0) {
      puVar4 = (undefined4 *)GetTimeSingletonPrimary();
      local_18 = *puVar4;
      uStack_14 = puVar4[1];
      local_10 = puVar4[2];
      NormalizeDate(&local_18);
      FUN_0056bd3c(&local_18,0x13);
      uVar2 = GetTimeSingletonPrimary();
      FUN_0056af44(uVar2,&local_18,0);
      if (extraout_r1 < 0) {
        return 0;
      }
      FUN_0056bc90(&local_18,9);
      uVar2 = GetTimeSingletonPrimary();
      FUN_0056af44(uVar2,&local_18,0);
      if (extraout_r1_00 < 0) {
        uVar2 = 1;
      }
      else {
        uVar2 = 2;
      }
      return uVar2;
    }
  }
  return 3;
}
```
