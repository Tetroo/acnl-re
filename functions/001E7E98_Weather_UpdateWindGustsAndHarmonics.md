# `Weather_UpdateWindGustsAndHarmonics` (0x001E7E98)

## 1. Overview
- **Subsystem:** Weather / Wind Simulation
- **Role:** Updates 5 active wind gust slots using attack/peak/decay triangle curves and applies dual-harmonic wind forces to foliage and environment vectors.
- **Address:** `0x001E7E98`
- **Status:** `done`

## 2. Arguments
- `void` (operates on global weather singleton arrays `DAT_009aa638`, `DAT_009b1978`..`DAT_009b1a50`).

## 3. Algorithm & Dynamic Formulas
1. Validates weather pattern table via `FUN_0061496c()`.
2. Loops through 5 discrete gust tracking slots (`iVar2 < 5`):
   - Increments gust frame: $\text{frame} = \text{gust\_frame}[iVar2] + 1$.
   - Evaluates three keyframe control points:
     - $\text{attack} = \text{DAT\_009aa64c}[iVar2]$
     - $\text{peak} = \text{DAT\_009aa660}[iVar2]$
     - $\text{decay} = \text{DAT\_009aa674}[iVar2]$
   - If $\text{attack} \le \text{frame} < \text{peak}$:
     $$f_{\text{ratio}} = \frac{\text{peak} - \text{frame}}{\text{peak} - \text{attack}}$$
   - If $\text{peak} \le \text{frame} < \text{decay}$:
     $$f_{\text{ratio}} = \frac{\text{frame} - \text{peak}}{\text{decay} - \text{peak}}$$
   - Wind force envelope: $W = 1.0 - f_{\text{ratio}}$.
   - Multiplies directional force vector from weather table and accumulates into global wind environment registers:
     - Primary wind force: `DAT_009b1978`
     - Secondary harmonic: `DAT_009b1988`
     - Foliage sway resonance: `DAT_009b19b8`
     - Tree canopy deflection: `DAT_009b1998`
     - Ambient turbulence: `DAT_009b1a38`
     - High-frequency leaf flutter: `DAT_009b1a48`
3. Normalizes all wind force vectors via `FUN_005696bc`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Weather_UpdateWindGustsAndHarmonics(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint in_fpscr;
  float fVar5;
  float fVar6;
  float local_60;
  float local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  float local_48;
  undefined4 local_44;
  
  iVar2 = FUN_0061496c();
  if (iVar2 == 0) {
    return;
  }
  uVar1 = 0x3f800000;
  iVar2 = 0;
  do {
    if ((byte)(&DAT_00951130)[iVar2] < 10) {
      uVar3 = (&DAT_009aa638)[iVar2] + 1;
      (&DAT_009aa638)[iVar2] = uVar3;
      if (uVar3 < (uint)(&DAT_009aa674)[iVar2]) {
        iVar4 = (&DAT_009aa660)[iVar2];
        if ((int)(&DAT_009aa64c)[iVar2] <= (int)uVar3) {
          if ((int)uVar3 < iVar4) {
            fVar5 = (float)VectorSignedToFloat(iVar4 - uVar3,(byte)(in_fpscr >> 0x16) & 3);
            fVar6 = (float)VectorSignedToFloat(iVar4 - (&DAT_009aa64c)[iVar2],
                                               (byte)(in_fpscr >> 0x16) & 3);
            fVar5 = fVar5 / fVar6;
          }
          else {
            fVar5 = (float)VectorSignedToFloat(uVar3 - iVar4,(byte)(in_fpscr >> 0x16) & 3);
            fVar6 = (float)VectorSignedToFloat((&DAT_009aa674)[iVar2] - iVar4,
                                               (byte)(in_fpscr >> 0x16) & 3);
            fVar5 = fVar5 / fVar6;
          }
          fVar5 = 1.0 - fVar5;
          iVar4 = FUN_0061496c();
          iVar4 = iVar4 + (uint)(byte)(&DAT_00951130)[iVar2] * 0x4c;
          local_60 = *(float *)(iVar4 + 0x10);
          local_5c = *(float *)(iVar4 + 0x14);
          local_58 = *(undefined4 *)(iVar4 + 0x18);
          local_50 = 0;
          local_4c = 0;
          local_48 = 0.0;
          local_54 = uVar1;
          local_44 = uVar1;
          FUN_0055c618(fVar5,&local_50,&local_60);
          DAT_009b1978 = DAT_009b1978 + extraout_s0;
          DAT_009b197c = DAT_009b197c + extraout_s1;
          DAT_009b1980 = DAT_009b1980 + extraout_s2;
          DAT_00951108 = 1;
        }
      }
      else {
        (&DAT_009aa638)[iVar2] = 0;
        (&DAT_00951130)[iVar2] = 10;
        (&DAT_009aa64c)[iVar2] = 0;
        (&DAT_009aa660)[iVar2] = 0;
        (&DAT_009aa674)[iVar2] = 0;
      }
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  FUN_005696bc(&DAT_009b1978);
  FUN_005696bc(&DAT_009b1988);
  FUN_005696bc(&DAT_009b19b8);
  FUN_005696bc(&DAT_009b1998);
  FUN_005696bc(&DAT_009b1a38);
  FUN_005696bc(&DAT_009b1a48);
  return;
}
```
