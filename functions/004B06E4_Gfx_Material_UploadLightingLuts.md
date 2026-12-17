# `Gfx_Material_UploadLightingLuts` (`0x004B06E4`)

- **Address:** `0x004B06E4`
- **Subsystem:** `Gfx`
- **Status:** `done`
- **Binary:** `exefs.elf` (EUR Multi5, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

## Summary

Uploads up to 6 PICA200 Fragment Lighting Lookup Tables (LUTs) from a CGFX material's fragment lighting table block (`param_2`) into the GPU command stream (`DAT_00973a7c`) via [`Gfx_Pica200_UploadLutCommands`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x00498274`), updates the cached PICA200 LUT input configuration globals, and emits registers `0x01D0..0x01D2` (`GPUREG_LIGHTING_LUTINPUT_ABS`, `GPUREG_LIGHTING_LUTINPUT_SELECT`, `GPUREG_LIGHTING_LUTINPUT_SCALE`). `[TOOL]`

## Verified Slot Mapping & Register Layout `[TOOL]`

- `param_1`: pointer to material fragment lighting flags block:
  - `*param_1 & 0x20`: enables Reflectance R/G/B LUTs (`bVar7`)
  - `*param_1 & 0x02`: enables Distribution 0 (`D0`) LUT
  - `*param_1 & 0x04`: enables Distribution 1 (`D1`) LUT (`local_30`)
  - `param_1[2] & 0xFF`: enables Fresnel (`FR`) LUT (`local_2c`)
- `param_2`: array of 6 relative offsets (`int32_t`, self-relative) to LUT reference entries (`{ uint32_t inputSelect; uint32_t inputScale; int32_t relLutPtr; }`):
  | `param_2` Index | PICA200 LUT Slot | `DAT_00974080` (`0x01D0` ABS) bit | `DAT_00974084`/`DAT_00974088` (`0x01D1`/`0x01D2`) shift |
  |---|---|---|---|
  | `param_2[0]` | `6` (`RR`) | `0x02000000` (bit 25) | `<< 24` (`0x18`) |
  | `param_2[1]` | `5` (`RG`) | `0x00200000` (bit 21) | `<< 20` (`0x14`) |
  | `param_2[2]` | `4` (`RB`) | `0x00020000` (bit 17) | `<< 16` (`0x10`) |
  | `param_2[3]` | `0` (`D0`) | `0x00000002` (bit 1) | `<< 0` |
  | `param_2[4]` | `1` (`D1`) | `0x00000020` (bit 5) | `<< 4` |
  | `param_2[5]` | `3` (`FR`) | `0x00002000` (bit 13) | `<< 12` (`0x0C`) |
- For each resolved LUT object `iVar2` (returned by `FUN_004a552c`, not yet reversed):
  - `*(char *)(iVar2 + 8) == '\0'` sets the corresponding ABS bit in `DAT_00974080` (`abs(input)` indexing `[0..1] -> [0..255]`).
  - `*(char *)(iVar2 + 8) != '\0'` clears the corresponding ABS bit in `DAT_00974080` (signed `[-1..1]` indexing: `[0..1] -> [0..127]`, `[-1..0] -> [128..255]`).
- Final PICA200 burst command written to `DAT_00973a7c`:
  - `word[0] = DAT_00974080` (`0x01D0` `LUTINPUT_ABS`)
  - `word[1] = 0x802f01d0` (burst header: 3 sequential registers starting at `0x01D0`, mask `0xF`)
  - `word[2] = DAT_00974084` (`0x01D1` `LUTINPUT_SELECT`)
  - `word[3] = DAT_00974088` (`0x01D2` `LUTINPUT_SCALE`)

> Note: `FUN_004a552c` (LUT reference resolver) has not been analyzed yet.

## Decompiled Implementation

```c
/* [TOOL] Uploads up to 6 PICA200 Fragment Lighting LUTs (slots 6=RR, 5=RG, 4=RB, 0=D0, 1=D1, 3=FR)
   via Gfx_Pica200_UploadLutCommands (0x00498274) and emits
   GPUREG_LIGHTING_LUTINPUT_ABS/SELECT/SCALE (0x01D0..0x01D2). */

void Gfx_Material_UploadLightingLuts(uint *param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  uint *puVar6;
  bool bVar7;
  int *local_30;
  uint local_2c;
  int local_28;
  
  piVar4 = (int *)0x0;
  uVar3 = *param_1;
  local_30 = (int *)(uint)((~uVar3 & 4) == 0);
  bVar7 = (~uVar3 & 0x20) == 0;
  local_2c = (uint)((param_1[2] & 0xff) != 0);
  if (*param_2 == 0) {
    piVar5 = (int *)0x0;
  }
  else {
    piVar5 = (int *)(*param_2 + (int)param_2);
  }
  if (piVar5 != (int *)0x0 && bVar7) {
    if (piVar5[2] == 0) {
      local_28 = 0;
    }
    else {
      local_28 = (int)piVar5 + piVar5[2] + 8;
    }
    iVar2 = FUN_004a552c(&local_28);
    if (*(char *)(iVar2 + 8) == '\0') {
      DAT_00974080 = DAT_00974080 | 0x2000000;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xfdffffff;
    }
    DAT_00974084 = DAT_00974084 & 0xf8ffffff | *piVar5 << 0x18;
    DAT_00974088 = DAT_00974088 & 0xf8ffffff | piVar5[1] << 0x18;
    Gfx_Pica200_UploadLutCommands(iVar2,6);
  }
  if (param_2[1] == 0) {
    puVar6 = (uint *)0x0;
  }
  else {
    puVar6 = (uint *)((int)param_2 + param_2[1] + 4);
  }
  if (puVar6 != (uint *)0x0 && bVar7) {
    if (puVar6[2] == 0) {
      local_28 = 0;
    }
    else {
      local_28 = (int)puVar6 + puVar6[2] + 8;
    }
    iVar2 = FUN_004a552c(&local_28);
    if (*(char *)(iVar2 + 8) == '\0') {
      DAT_00974080 = DAT_00974080 | 0x200000;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xffdfffff;
    }
    DAT_00974084 = DAT_00974084 & 0xff8fffff | (*puVar6 & 0xff) << 0x14;
    DAT_00974088 = DAT_00974088 & 0xff8fffff | (puVar6[1] & 0xff) << 0x14;
    Gfx_Pica200_UploadLutCommands(iVar2,5);
  }
  if (param_2[2] == 0) {
    puVar6 = (uint *)0x0;
  }
  else {
    puVar6 = (uint *)((int)param_2 + param_2[2] + 8);
  }
  if (puVar6 != (uint *)0x0 && bVar7) {
    if (puVar6[2] == 0) {
      local_28 = 0;
    }
    else {
      local_28 = (int)puVar6 + puVar6[2] + 8;
    }
    iVar2 = FUN_004a552c(&local_28);
    if (*(char *)(iVar2 + 8) == '\0') {
      DAT_00974080 = DAT_00974080 | 0x20000;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xfffdffff;
    }
    DAT_00974084 = DAT_00974084 & 0xfff8ffff | (*puVar6 & 0xff) << 0x10;
    DAT_00974088 = DAT_00974088 & 0xfff8ffff | (puVar6[1] & 0xff) << 0x10;
    Gfx_Pica200_UploadLutCommands(iVar2,4);
  }
  if (param_2[3] == 0) {
    puVar6 = (uint *)0x0;
  }
  else {
    puVar6 = (uint *)((int)param_2 + param_2[3] + 0xc);
  }
  if (puVar6 != (uint *)0x0 && (~uVar3 & 2) == 0) {
    if (puVar6[2] == 0) {
      local_28 = 0;
    }
    else {
      local_28 = (int)puVar6 + puVar6[2] + 8;
    }
    iVar2 = FUN_004a552c(&local_28);
    if (*(char *)(iVar2 + 8) == '\0') {
      DAT_00974080 = DAT_00974080 | 2;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xfffffffd;
    }
    DAT_00974084 = *puVar6 & 0xff | DAT_00974084 & 0xfffffff8;
    DAT_00974088 = puVar6[1] & 0xff | DAT_00974088 & 0xfffffff8;
    Gfx_Pica200_UploadLutCommands(iVar2,0);
  }
  if (param_2[4] == 0) {
    puVar6 = (uint *)0x0;
  }
  else {
    puVar6 = (uint *)(param_2[4] + (int)(param_2 + 4));
  }
  piVar5 = param_2 + 4;
  if (puVar6 != (uint *)0x0) {
    piVar5 = local_30;
  }
  if (puVar6 != (uint *)0x0 && piVar5 != (int *)0x0) {
    if (puVar6[2] == 0) {
      local_30 = (int *)0x0;
    }
    else {
      local_30 = (int *)((int)puVar6 + puVar6[2] + 8);
    }
    iVar2 = FUN_004a552c(&local_30);
    if (*(char *)(iVar2 + 8) == '\0') {
      DAT_00974080 = DAT_00974080 | 0x20;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xffffffdf;
    }
    DAT_00974084 = DAT_00974084 & 0xffffff8f | (*puVar6 & 0xff) << 4;
    DAT_00974088 = DAT_00974088 & 0xffffff8f | (puVar6[1] & 0xff) << 4;
    Gfx_Pica200_UploadLutCommands(iVar2,1);
  }
  uVar3 = param_2[5];
  if (uVar3 == 0) {
    puVar6 = (uint *)0x0;
  }
  else {
    puVar6 = (uint *)((int)(param_2 + 5) + uVar3);
  }
  if (puVar6 != (uint *)0x0) {
    uVar3 = local_2c;
  }
  if (puVar6 != (uint *)0x0 && uVar3 != 0) {
    if (puVar6[2] != 0) {
      piVar4 = (int *)((int)puVar6 + puVar6[2] + 8);
    }
    local_30 = piVar4;
    iVar2 = FUN_004a552c(&local_30);
    if (*(char *)(iVar2 + 8) == '\0') {
      DAT_00974080 = DAT_00974080 | 0x2000;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xffffdfff;
    }
    DAT_00974084 = DAT_00974084 & 0xffff8fff | (*puVar6 & 0xff) << 0xc;
    DAT_00974088 = DAT_00974088 & 0xffff8fff | (puVar6[1] & 0xff) << 0xc;
    Gfx_Pica200_UploadLutCommands(iVar2,3);
  }
  uVar1 = DAT_00974088;
  uVar3 = DAT_00974084;
  *DAT_00973a7c = DAT_00974080;
  DAT_00973a7c[1] = 0x802f01d0;
  DAT_00973a7c[2] = uVar3;
  DAT_00973a7c[3] = uVar1;
  DAT_00973a7c = DAT_00973a7c + 4;
  return;
}
```
