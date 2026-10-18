# 006EE3CC — Gfx_Shadow_SubmitCircleShadow & Gfx Shadow Pipeline

> [!NOTE]
> **Subsystem:** Graphics / Shadow & Visibility Engine  
> **Status:** `done` (100% verified against disassembly & decompiler)  
> **Target Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)  
> **Entry Point:** `0x006EE3CC`  
> **Related Functions:**  
> - `0x00134540` (`Math_Matrix4x3_Copy`)  
> - `0x00148918` (`Gfx_Matrix4x3_PackGpuUniform`)  
> - `0x0028EC28` (`Gfx_Shadow_ApplyDeformationMatrix`)  
> - `0x00528040` (`Gfx_Shadow_UpdateSunDirectionByTime`)  
> - `0x005443E8` (`Math_Matrix4x3_Scale`)  
> - `0x006EE508` (`Gfx_Shadow_BuildTransformMatrix`)  
> - `0x001F4B0C` (`Actor_AcObjectBase_Draw`)  

---

## 1. Overview & Architecture

In *Animal Crossing: New Leaf*, ground shadows for actors (villagers, player, furniture, items) are not rendered via depth shadow-mapping (due to Nintendo 3DS PICA200 hardware fillrate constraints). Instead, the engine employs a dynamic geometric ellipse projector:

1. **Daily Sun Light Trajectory:** `Gfx_Shadow_UpdateSunDirectionByTime` (`0x00528040`) samples real-time clock (RTC) hour and minute from `GetTimeSingletonPrimary()`. It computes:
   - A 16-bit binary angle (`DAT_0094F5A8`) scaled by $182.04445 = \frac{65536}{360^\circ}$.
   - A shadow elongation factor (`DAT_0094F5CC` and `DAT_0094F5D0`).
   - A horizontal shear factor (`DAT_0094F5D4`).
2. **Transform Setup:** `Gfx_Shadow_BuildTransformMatrix` (`0x006EE508`) constructs a $4 \times 3$ affine world matrix with actor position (`Vector3f`), facing orientation angle (`Math_SinIdx`, `Math_CosIdx`), and radii.
3. **Deformation & GPU Uniform Submission:** `Gfx_Shadow_ApplyDeformationMatrix` (`0x0028EC28`) applies sun rotation, shearing, and scaling (`Math_Matrix4x3_Scale`). Finally, `Gfx_Matrix4x3_PackGpuUniform` (`0x00148918`) reorders matrix elements into PICA200 uniform registers tagged with command `0xBF02C1`.
4. **Queue Enqueue:** `Gfx_Shadow_SubmitCircleShadow` (`0x006EE3CC`) inserts the shadow instance into the active shadow render linked list (`DAT_00AC0854`).

---

## 2. Decompiled Implementation [TOOL]

### `Gfx_Shadow_SubmitCircleShadow` (`0x006EE3CC`)

```c
void Gfx_Shadow_SubmitCircleShadow(
    float radiusX, float radiusZ, float yOffset,
    float shadowParam, const float *position,
    short facingAngle, int flag1, byte flag2, short shadowType)
{
  float *pfVar1;
  int node;
  int timeObj;
  byte bVar4;
  float in_s3;
  float fVar5;
  float matrix[12];
  
  node = DAT_00956318;
  if (DAT_00956318 != 0) {
    fVar5 = 0.0f;
    if ((0.0f <= in_s3) && (fVar5 = in_s3, 1.0f < in_s3)) {
      fVar5 = 1.0f;
    }
    pfVar1 = (float *)(DAT_00956318 + 0x7c);
    DAT_00956318 = *(int *)(DAT_00956318 + 0x88);
    *pfVar1 = fVar5;
    
    // Build initial world transform matrix from position, angle, and radius
    Gfx_Shadow_BuildTransformMatrix(radiusX, radiusZ, yOffset, (undefined4*)node, (undefined4*)position,
                                   facingAngle, flag1, flag2, shadowType);
                                   
    if (((*(byte *)(node + 0x84) & 0x10) == 0) && (*(byte *)(node + 0x85) < 0x1b)) {
      *(byte *)(node + 0x84) = *(byte *)(node + 0x84) | 0x10;
      *(undefined4 *)(node + 0x88) = (&DAT_00ac0854)[*(byte *)(node + 0x85)];
      (&DAT_00ac0854)[*(byte *)(node + 0x85)] = node;
      if ((&DAT_00ac08c0)[*(byte *)(node + 0x85)] == 0) {
        (&DAT_00ac08c0)[*(byte *)(node + 0x85)] = node;
      }
      
      if (((*(byte *)(node + 0x84) & 1) != 0) && ((*(byte *)(node + 0x84) & 0x20) == 0)) {
        if (DAT_0094f5a6 == -1) {
          Gfx_Shadow_UpdateSunDirectionByTime();
          timeObj = GetTimeSingletonPrimary();
          DAT_0094f5a6 = (short)*(char *)(timeObj + 8) + (ushort)*(byte *)(timeObj + 7) * 0x100;
        }
        if ((DAT_0094f5a4 != '\0') && (*(short *)(node + 0x82) != DAT_0094f5a6)) {
          Math_Matrix4x3_Copy(matrix, (const float*)node);
          bVar4 = *(byte *)(node + 0x84) & 2;
          if ((*(byte *)(node + 0x84) & 2) != 0) {
            bVar4 = 1;
          }
          Gfx_Shadow_ApplyDeformationMatrix(matrix, node, bVar4);
          *(uint *)(node + 0x3c) = *(byte *)(DAT_00996ad0 + 2) | 0x80000000;
          *(undefined4 *)(node + 0x40) = 0xf02c0;
          Gfx_Matrix4x3_PackGpuUniform((float*)(node + 0x44), matrix, 0xbf02c1);
          *(short *)(node + 0x82) = DAT_0094f5a6;
        }
        return;
      }
    }
  }
  return;
}
```

---

## 3. Daily Sun Direction & Shadow Angle Algorithm [TOOL]

Function `Gfx_Shadow_UpdateSunDirectionByTime` (`0x00528040`):

```c
void Gfx_Shadow_UpdateSunDirectionByTime(void)
{
  int timeObj = GetTimeSingletonPrimary();
  float hour = (float)(*(char *)(timeObj + 7));
  float minute = (float)(*(char *)(timeObj + 8));
  float timeDec = hour + minute * (1.0f / 60.0f); // 0.016666668
  uint angleIdx;
  
  if (timeDec < 6.0f) { // 00:00 .. 06:00
    DAT_0094f5cc = timeDec * (1.0f / 6.0f) * 0.05f + 1.0f;
    angleIdx = (uint)((90.0f - timeDec * (1.0f / 6.0f) * 15.0f) * 182.04445f);
  }
  else if (timeDec < 12.0f) { // 06:00 .. 12:00
    timeDec = (12.0f - timeDec) * (1.0f / 6.0f);
    DAT_0094f5cc = timeDec * 0.05f + 1.0f;
    angleIdx = (uint)(timeDec * 75.0f * 182.04445f);
  }
  else if (timeDec < 18.0f) { // 12:00 .. 18:00
    timeDec = (timeDec - 12.0f) * (1.0f / 6.0f);
    DAT_0094f5cc = timeDec * 0.05f + 1.0f;
    angleIdx = (uint)(-(int)(timeDec * 75.0f * 182.04445f));
  }
  else { // 18:00 .. 24:00
    timeDec = (24.0f - timeDec) * (1.0f / 6.0f);
    DAT_0094f5cc = timeDec * 0.05f + 1.0f;
    angleIdx = (uint)(-(int)((90.0f - timeDec * 15.0f) * 182.04445f));
  }
  
  DAT_0094f5a8 = (short)angleIdx;
  DAT_0094f5d0 = 1.0f - DAT_0094f5cc;
  
  float sinVal = (float)Math_SinIdx(angleIdx & 0xFFFF);
  float shear = (sinVal * DAT_0094f5d0) / -0.05f;
  if (1.0f < shear) {
    shear = 1.0f;
  }
  DAT_0094f5d4 = shear * -0.15f;
  DAT_0094f5d8 = 0.0f;
}
```

---

## 4. Constant & Unit Reference [DERIVED]

- **Degree to Index Conversion:**  
  $$1^\circ = \frac{65536}{360} \approx 182.044444\dots \quad (\text{represented as } 182.04445f \text{ in binary single-precision float})$$
- **Sun Elongation Range:**  
  $$\text{Scale}_{\min} = 1.0f, \quad \text{Scale}_{\max} = 1.05f$$
- **Shear Amplitude:**  
  $$\text{Shear}_{\max} = -0.15f$$
