# `Gfx_RenderCtx_EmitLightSource` (`0x00494B10`)

- **Address:** `0x00494B10`
- **Subsystem:** `Gfx`
- **Status:** `done`
- **Binary:** `exefs.elf` (EUR Multi5, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

## Summary

Emits PICA200 fragment light source registers for light index `param_2` (`0..7`) from light instance `param_3` (whose resource descriptor is at `*(int *)(param_3 + 8)`). `[TOOL]`

## Verified Behavior `[TOOL]`

- Light type `*(int *)(iVar11 + 0xB8)`:
  - `0` (**Directional**): transforms direction `(param_3 + 0x17C..0x184, w=0.0)` into view space via `FUN_00495684`, negates it, emits via `FUN_00498364`, sets directional bit in `DAT_009740a0` (`w == 0.0`), and disables spot/distance attenuation bits in `DAT_009740a8` and `DAT_009740ac`.
  - `1` (**Point**): optionally uploads distance attenuation LUT (offset `iVar11 + 0x118`, slot `param_2 + 0x0F`, PICA register burst at `0x014A + param_2 * 0x10` — note `0x8017014A = -0x7fe8feb6`), transforms world position `(param_3 + 0x98, 0xA8, 0xB8, w=1.0)` via `FUN_00495684`, and emits via `FUN_00498364`.
  - `2` (**Spot**):
    - Uploads spot LUT (offset `iVar11 + 0x11C`, slot `param_2 + 7`) and updates `DAT_00974080` bit `0x200` (ABS), `DAT_00974084`/`DAT_00974088` shift `8` (`SP`).
    - Optionally uploads distance attenuation LUT (offset `iVar11 + 0x118`, slot `param_2 + 0x0F`).
    - Transforms both direction `(w=0)` and position `(w=1)` into view space, manually packs position `(x, y, z)` to IEEE-754 half-float (16-bit) and negated direction `(-dx, -dy, -dz)` to signed 13-bit fixed-point (`((int)((-v + 2.0) * 2048.0 - 4096.0)) & 0x1FFF`), and appends the burst (`0x0144 + param_2 * 0x10`, header `0x803F0144 = -0x7fc0febc`) via `FUN_0014e338`.

> Note: Helper functions `FUN_00495684`, `FUN_00498364`, and `FUN_0014e338` have not been individually reversed yet.

## Decompiled Implementation

```c
/* [TOOL] Emits PICA200 light source commands (type 0=Directional, 1=Point, 2=Spot), packing
   half-float position and 13-bit direction vector, and uploading distance/spot LUTs via
   Gfx_Pica200_UploadLutCommands. */

void Gfx_RenderCtx_EmitLightSource(int param_1,uint param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  uint *puVar5;
  uint uVar6;
  int iVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  bool bVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float local_a8;
  float local_a4;
  float fStack_a0;
  float local_9c;
  float local_88;
  float local_84;
  float local_80;
  float local_7c;
  uint local_78;
  int local_74;
  uint local_70;
  uint local_6c;
  uint local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  undefined4 local_54;
  
  iVar11 = *(int *)(param_3 + 8);
  uVar1 = 1 << (param_2 & 0xff);
  iVar2 = *(int *)(iVar11 + 0xb8);
  fVar18 = 0.0;
  local_74 = *(int *)(param_1 + 0xa4) + 0x148;
  if (iVar2 == 0) {
    local_88 = *(float *)(param_3 + 0x17c);
    local_84 = *(float *)(param_3 + 0x180);
    local_80 = *(float *)(param_3 + 0x184);
    local_7c = 0.0;
    FUN_00495684(param_1,&local_88,local_74);
    local_a8 = -local_88;
    local_9c = -local_7c;
    local_a4 = -local_84;
    fStack_a0 = -local_80;
    FUN_00498364(param_2,&local_a8);
    if (local_7c == 0.0) {
      DAT_009740a0 = DAT_009740a0 | uVar1;
    }
    else {
      DAT_009740a0 = DAT_009740a0 & ~uVar1;
    }
    DAT_009740a8 = DAT_009740a8 | uVar1;
    DAT_009740ac = DAT_009740ac | uVar1;
    return;
  }
  iVar12 = param_2 * 0x10 + -0x7fe8feb6;
  if (iVar2 == 1) {
    DAT_009740a8 = uVar1 | DAT_009740a8;
    if ((~*(uint *)(iVar11 + 0x18) & 4) == 0) {
      iVar2 = *(int *)(iVar11 + 0x118);
      if (iVar2 == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = iVar11 + 0x118 + iVar2;
      }
      if (iVar3 == 0) goto LAB_00494e4c;
      DAT_009740ac = DAT_009740ac & ~uVar1;
      if (iVar2 == 0) {
        piVar4 = (int *)0x0;
      }
      else {
        piVar4 = (int *)(iVar11 + 0x118 + iVar2);
      }
      if (*piVar4 != -0x80000000) {
        if (*piVar4 == 0x40000000) {
          iVar2 = piVar4[3];
          if (iVar2 == 0) {
            piVar4 = (int *)0x0;
          }
          else {
            piVar4 = (int *)((int)(piVar4 + 3) + iVar2);
          }
        }
        else {
          piVar4 = (int *)0x0;
        }
      }
      Gfx_Pica200_UploadLutCommands(piVar4,param_2 + 0xf & 0xff);
      uVar8 = *(undefined4 *)(iVar11 + 300);
      DAT_00973a7c[2] = *(undefined4 *)(iVar11 + 0x128);
      DAT_00973a7c[3] = 0;
      *DAT_00973a7c = uVar8;
      DAT_00973a7c[1] = iVar12;
      DAT_00973a7c = DAT_00973a7c + 4;
    }
    else {
LAB_00494e4c:
      DAT_009740ac = uVar1 | DAT_009740ac;
    }
    local_88 = *(float *)(param_3 + 0x98);
    local_84 = *(float *)(param_3 + 0xa8);
    local_80 = *(float *)(param_3 + 0xb8);
    local_7c = 1.0;
    FUN_00495684(param_1,&local_88,local_74);
    FUN_00498364(param_2,&local_88);
    goto joined_r0x00494e98;
  }
  if (iVar2 != 2) {
    return;
  }
  iVar2 = *(int *)(iVar11 + 0x11c);
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar11 + 0x11c + iVar2;
  }
  if (iVar3 != 0) {
    DAT_009740a8 = DAT_009740a8 & ~uVar1;
    if (iVar2 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = iVar11 + 0x11c + iVar2;
    }
    iVar3 = *(int *)(iVar2 + 8);
    if (iVar3 == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = (int *)(iVar2 + 8 + iVar3);
    }
    if (*piVar4 != -0x80000000) {
      if (*piVar4 == 0x40000000) {
        iVar2 = piVar4[3];
        if (iVar2 == 0) {
          piVar4 = (int *)0x0;
        }
        else {
          piVar4 = (int *)((int)(piVar4 + 3) + iVar2);
        }
      }
      else {
        piVar4 = (int *)0x0;
      }
    }
    Gfx_Pica200_UploadLutCommands(piVar4,param_2 + 7 & 0xff);
    iVar2 = *(int *)(iVar11 + 0x11c);
    if (iVar2 == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = iVar11 + 0x11c + iVar2;
    }
    iVar7 = *(int *)(iVar3 + 8);
    if (iVar7 == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = (int *)(iVar3 + 8 + iVar7);
    }
    if (*piVar4 != -0x80000000) {
      if (*piVar4 == 0x40000000) {
        iVar3 = piVar4[3];
        if (iVar3 == 0) {
          piVar4 = (int *)0x0;
        }
        else {
          piVar4 = (int *)((int)(piVar4 + 3) + iVar3);
        }
      }
      else {
        piVar4 = (int *)0x0;
      }
    }
    if ((char)piVar4[2] == '\0') {
      DAT_00974080 = DAT_00974080 | 0x200;
    }
    else {
      DAT_00974080 = DAT_00974080 & 0xfffffdff;
    }
    if (iVar2 != 0) {
      puVar5 = (uint *)(iVar11 + 0x11c + iVar2);
    }
    else {
      puVar5 = (uint *)0x0;
    }
    DAT_00974084 = DAT_00974084 & 0xfffff8ff | (*puVar5 & 0xff) << 8;
    if (iVar2 != 0) {
      iVar2 = iVar11 + 0x11c + iVar2;
    }
    else {
      iVar2 = 0;
    }
    DAT_00974088 = DAT_00974088 & 0xfffff8ff | (*(uint *)(iVar2 + 4) & 0xff) << 8;
  }
  if ((~*(uint *)(iVar11 + 0x18) & 4) == 0) {
    iVar2 = *(int *)(iVar11 + 0x118);
    if (iVar2 == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = iVar11 + 0x118 + iVar2;
    }
    if (iVar3 == 0) goto LAB_00494f7c;
    DAT_009740ac = DAT_009740ac & ~uVar1;
    if (iVar2 == 0) {
      piVar4 = (int *)0x0;
    }
    else {
      piVar4 = (int *)(iVar2 + iVar11 + 0x118);
    }
    if (*piVar4 != -0x80000000) {
      if (*piVar4 == 0x40000000) {
        iVar2 = piVar4[3];
        if (iVar2 == 0) {
          piVar4 = (int *)0x0;
        }
        else {
          piVar4 = (int *)((int)(piVar4 + 3) + iVar2);
        }
      }
      else {
        piVar4 = (int *)0x0;
      }
    }
    Gfx_Pica200_UploadLutCommands(piVar4,param_2 + 0xf & 0xff);
    uVar8 = *(undefined4 *)(iVar11 + 0x128);
    uVar13 = *(undefined4 *)(iVar11 + 300);
    DAT_00973a7c[1] = iVar12;
    *DAT_00973a7c = uVar13;
    DAT_00973a7c[2] = uVar8;
    DAT_00973a7c[3] = 0;
    DAT_00973a7c = DAT_00973a7c + 4;
  }
  else {
LAB_00494f7c:
    DAT_009740ac = DAT_009740ac | uVar1;
  }
  local_60 = *(float *)(param_3 + 0x17c);
  local_5c = *(float *)(param_3 + 0x180);
  local_58 = *(float *)(param_3 + 0x184);
  local_54 = 0;
  FUN_00495684(param_1,&local_60,local_74);
  local_70 = *(uint *)(param_3 + 0x98);
  local_6c = *(uint *)(param_3 + 0xa8);
  local_68 = *(uint *)(param_3 + 0xb8);
  local_64 = 1.0;
  FUN_00495684(param_1,&local_70,local_74);
  uVar10 = local_70 & 0x7fffff;
  uVar9 = 0;
  if ((local_70 & 0x80000000) != 0) {
    uVar9 = 0x8000;
  }
  bVar14 = (local_70 & 0x7fffffff) == 0;
  if (bVar14) {
    uVar10 = uVar10 >> 0xd;
  }
  local_74 = 0;
  uVar6 = 0;
  if (bVar14) {
LAB_00495050:
    uVar9 = uVar10 | uVar9 | (uVar6 & 0x1f) << 10;
  }
  else {
    uVar6 = ((local_70 & 0x7fffffff) >> 0x17) - 0x70;
    uVar10 = uVar10 >> 0xd;
    if (-1 < (int)uVar6) {
      if ((int)uVar6 < 0x20) goto LAB_00495050;
      uVar9 = 0x7c00;
    }
  }
  uVar10 = 0;
  if ((local_6c & 0x80000000) != 0) {
    uVar10 = 0x8000;
  }
  if ((local_6c & 0x7fffffff) == 0) {
    uVar6 = 0;
LAB_0049509c:
    uVar10 = (local_6c & 0x7fffff) >> 0xd | uVar10 | (uVar6 & 0x1f) << 10;
  }
  else {
    uVar6 = ((local_6c & 0x7fffffff) >> 0x17) - 0x70;
    if (-1 < (int)uVar6) {
      if ((int)uVar6 < 0x20) goto LAB_0049509c;
      uVar10 = 0x7c00;
    }
  }
  local_84 = (float)(param_2 * 0x10 + -0x7fc0febc);
  local_88 = (float)(uVar9 & 0xffff | uVar10 << 0x10);
  local_80 = 0.0;
  if ((local_68 & 0x80000000) != 0) {
    local_80 = 4.59177e-41;
  }
  if ((local_68 & 0x7fffffff) == 0) {
    uVar10 = 0;
LAB_004950f8:
    local_80 = (float)((local_68 & 0x7fffff) >> 0xd | (uint)local_80 | (uVar10 & 0x1f) << 10);
  }
  else {
    uVar10 = ((local_68 & 0x7fffffff) >> 0x17) - 0x70;
    if (-1 < (int)uVar10) {
      if ((int)uVar10 < 0x20) goto LAB_004950f8;
      local_80 = 4.44828e-41;
    }
  }
  fVar19 = 8191.0;
  fVar15 = (-local_60 + 2.0) * 2048.0;
  fVar17 = fVar18;
  if ((0.0 <= fVar15) && (fVar17 = fVar15, 0x45ffffff < (int)fVar15)) {
    fVar17 = fVar19;
  }
  fVar16 = (-local_5c + 2.0) * 2048.0;
  fVar15 = fVar18;
  if ((0.0 <= fVar16) && (fVar15 = fVar16, 0x45ffffff < (int)fVar16)) {
    fVar15 = fVar19;
  }
  local_7c = (float)((int)(fVar17 - 4096.0) & 0x1fffU | ((int)(fVar15 - 4096.0) & 0x1fffU) << 0x10);
  fVar17 = (-local_58 + 2.0) * 2048.0;
  if ((0.0 <= fVar17) && (fVar18 = fVar17, 0x45ffffff < (int)fVar17)) {
    fVar18 = fVar19;
  }
  local_78 = (int)(fVar18 - 4096.0) & 0x1fff;
  DAT_00973a7c = (undefined4 *)FUN_0014e338(DAT_00973a7c,&local_88);
  local_7c = local_64;
joined_r0x00494e98:
  if (local_7c == 0.0) {
    DAT_009740a0 = DAT_009740a0 | uVar1;
  }
  else {
    DAT_009740a0 = DAT_009740a0 & ~uVar1;
  }
  return;
}
```
