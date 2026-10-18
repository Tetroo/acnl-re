# `Weather_BsWeatherRain_UpdateParticles` (0x00229D10)

## 1. Overview
- **Subsystem:** Weather / Precipitation Particles
- **Role:** Computes the dynamic rain droplet particle emission count, supporting steady-state target rates (32 for Light Rain, 128 for Heavy Rain/Storm) and a 30-second linear crossfade across top-of-hour weather transitions.
- **Address:** `0x00229D10`
- **Status:** `done`

## 2. Arguments & Return Value
- `void`
- **Return Value:** Integer active rain particle count to render in current frame.

## 3. Algorithm & Crossfade Logic
1. **Target Rate Resolution:**
   - Queries current weather type: `iVar2 = Thunk_ResolveWeatherType()`.
   - If Type 3 (Light Rain): Target = `0x20` (32 particles).
   - If Type 4 (Heavy Rain / Thunderstorm): Target = `0x80` (128 particles).
   - Otherwise: Target = `0` particles.
2. **Top-of-Hour Detection:**
   - Queries current minute `*(char*)(time + 8)` and second `*(char*)(time + 9)`.
   - If minute != 0 or second > 29 (`s > 29`): steady state reached, returns integer target immediately.
3. **Linear 30-Second Crossfade ($s \in [0, 29]$):**
   - Queries previous hour weather type via `FUN_0062e470()`.
   - Computes normalized progress scalar:
     $$t = s \times 0.033333335 = \frac{s}{30.0}$$
   - Interpolates between previous hour count (`uVar1`) and current hour count (`iVar2`):
     $$\text{Count}_{\text{active}} = \text{Target}_{\text{curr}} \times t + \text{Target}_{\text{prev}} \times (1.0 - t)$$
   - Returns interpolated count cast to integer `(int)fVar6`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Weather_BsWeatherRain_UpdateParticles(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint in_fpscr;
  float fVar5;
  float fVar6;
  float fVar7;
  
  uVar1 = Core_GetStateIndex();
  iVar2 = Core_CheckStateFlag(0x200000,uVar1);
  if (iVar2 == 0) {
    iVar2 = Thunk_ResolveWeatherType();
    if (iVar2 == 3) {
      iVar2 = 0x20;
    }
    else if (iVar2 == 4) {
      iVar2 = 0x80;
    }
    else {
      iVar2 = 0;
    }
    iVar3 = GetTimeSingletonPrimary();
    if ((*(char *)(iVar3 + 8) != '\0') ||
       (iVar3 = GetTimeSingletonPrimary(), '\x1d' < *(char *)(iVar3 + 9))) {
      return iVar2;
    }
    uVar1 = 0;
    iVar3 = FUN_0062e470();
    if (iVar3 == 3) {
      uVar1 = 0x20;
    }
    else if (iVar3 == 4) {
      uVar1 = 0x80;
    }
    iVar3 = GetTimeSingletonPrimary();
    fVar7 = (float)VectorSignedToFloat(iVar2,(byte)(in_fpscr >> 0x16) & 3);
    fVar6 = (float)VectorSignedToFloat((int)*(char *)(iVar3 + 9),(byte)(in_fpscr >> 0x16) & 3);
    fVar5 = (float)VectorSignedToFloat(uVar1,(byte)(in_fpscr >> 0x16) & 3);
    fVar6 = fVar7 * fVar6 * 0.033333335 + fVar5 * (1.0 - fVar6 * 0.033333335);
  }
  else {
    uVar1 = 0;
    uVar4 = 0;
    FUN_0056a580();
    iVar2 = FUN_0062e374();
    if (iVar2 == 3) {
      uVar1 = 0x20;
    }
    else if (iVar2 == 4) {
      uVar1 = 0x80;
    }
    FUN_0056a580();
    iVar2 = FUN_0062e500();
    if (iVar2 == 3) {
      uVar4 = 0x20;
    }
    else if (iVar2 == 4) {
      uVar4 = 0x80;
    }
    fVar6 = (float)VectorSignedToFloat(uVar1,(byte)(in_fpscr >> 0x16) & 3);
    fVar7 = (float)VectorSignedToFloat(uVar4,(byte)(in_fpscr >> 0x16) & 3);
    fVar5 = (float)FUN_001e7e5c();
    fVar6 = fVar6 + (fVar7 - fVar6) * fVar5;
  }
  return (int)fVar6;
}
```
