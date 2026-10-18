# Camera_CheckFrustumIntersection (0x00743CFC)

## Function Metadata
- **Address:** `0x00743CFC`
- **Subsystem:** `Core` / `Camera`
- **Symbols:** `Camera_CheckFrustumIntersection`
- **Target Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, Title ID `0004000000198F00`)
- **Status:** `done` (Byte-exact decompilation verified)

---

## Overview
`Camera_CheckFrustumIntersection` evaluates whether a 3D bounding sphere intersects or is enclosed by the camera view frustum. It implements an optimized hierarchical 6-plane rejection test:
1. Projects the sphere center $(X, Y, Z)$ into camera view-space depth $Z_{\text{view}}$ using view transformation coefficients (`param_1[8..11]`).
2. Performs fast axial culling against near and far clipping bounds (`param_1[0x1C]`, `param_1[0x1D]`).
3. Projects $(X, Y, Z)$ to lateral camera axis $X_{\text{view}}$ (`param_1[0..3]`) and evaluates against left/right boundary plane normals (`param_1[0x0C]`, `param_1[0x0E]`, `param_1[0x10]`, `param_1[0x12]`).
4. Projects $(X, Y, Z)$ to vertical camera axis $Y_{\text{view}}$ (`param_1[4..7]`) and evaluates against top/bottom boundary plane normals (`param_1[0x15]`, `param_1[0x16]`, `param_1[0x19]`, `param_1[0x1A]`).

Returns `1` if the bounding sphere is visible (intersects or inside the frustum), or `0` if it is completely culled.

---

## Decompiled Implementation (Ghidra 12.1.3 MCP)
```c
/* Tests a 3D bounding sphere (x, y, z, radius) against the 6 camera frustum planes
   (near, far, left, right, top, bottom) in view space. Returns 1 if intersecting/inside,
   0 if completely culled. */

undefined4 Camera_CheckFrustumIntersection(float *param_1,float *param_2)

{
  undefined4 uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar6 = *param_2;
  fVar3 = param_2[3];
  fVar4 = param_2[1];
  fVar5 = param_2[2];
  fVar2 = param_1[9] * fVar4 + param_1[10] * fVar5 + param_1[0xb] + param_1[8] * fVar6;
  if ((((param_1[0x1c] < fVar2 - fVar3) || (fVar2 + fVar3 < param_1[0x1d])) ||
      (fVar7 = param_1[1] * fVar4 + param_1[2] * fVar5 + param_1[3] + *param_1 * fVar6,
      fVar3 < fVar7 * param_1[0xc] + fVar2 * param_1[0xe])) ||
     (((fVar3 < fVar7 * param_1[0x10] + fVar2 * param_1[0x12] ||
       (fVar4 = param_1[5] * fVar4 + param_1[6] * fVar5 + param_1[7] + param_1[4] * fVar6,
       fVar3 < fVar4 * param_1[0x15] + fVar2 * param_1[0x16])) ||
      (fVar3 < fVar4 * param_1[0x19] + fVar2 * param_1[0x1a])))) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}
```

---

## Parameters & Data Layout

### `param_2` — Bounding Sphere (`const float sphere[4]`)
- `sphere[0]` (`fVar6`): Sphere center $X$.
- `sphere[1]` (`fVar4`): Sphere center $Y$.
- `sphere[2]` (`fVar5`): Sphere center $Z$.
- `sphere[3]` (`fVar3`): Sphere radius $R$.

### `param_1` — Camera Frustum Context (`const float frustum[]`)
- `frustum[0..3]`: Transform row for camera lateral axis ($X_{\text{view}}$):
  $$X_{\text{view}} = \text{frustum}[0] \cdot X + \text{frustum}[1] \cdot Y + \text{frustum}[2] \cdot Z + \text{frustum}[3]$$
- `frustum[4..7]`: Transform row for camera vertical axis ($Y_{\text{view}}$):
  $$Y_{\text{view}} = \text{frustum}[4] \cdot X + \text{frustum}[5] \cdot Y + \text{frustum}[6] \cdot Z + \text{frustum}[7]$$
- `frustum[8..11]`: Transform row for camera depth axis ($Z_{\text{view}}$):
  $$Z_{\text{view}} = \text{frustum}[8] \cdot X + \text{frustum}[9] \cdot Y + \text{frustum}[10] \cdot Z + \text{frustum}[11]$$
- `frustum[0x1C]`, `frustum[0x1D]`: Depth bounds (near / far clipping limits):
  - Cull if $Z_{\text{view}} - R > \text{frustum}[0x1C]$
  - Cull if $Z_{\text{view}} + R < \text{frustum}[0x1D]$
- `frustum[0x0C]`, `frustum[0x0E]`: Left plane slope normal coefficients:
  - Cull if $R < X_{\text{view}} \cdot \text{frustum}[0x0C] + Z_{\text{view}} \cdot \text{frustum}[0x0E]$
- `frustum[0x10]`, `frustum[0x12]`: Right plane slope normal coefficients:
  - Cull if $R < X_{\text{view}} \cdot \text{frustum}[0x10] + Z_{\text{view}} \cdot \text{frustum}[0x12]$
- `frustum[0x15]`, `frustum[0x16]`: Top plane slope normal coefficients:
  - Cull if $R < Y_{\text{view}} \cdot \text{frustum}[0x15] + Z_{\text{view}} \cdot \text{frustum}[0x16]$
- `frustum[0x19]`, `frustum[0x1A]`: Bottom plane slope normal coefficients:
  - Cull if $R < Y_{\text{view}} \cdot \text{frustum}[0x19] + Z_{\text{view}} \cdot \text{frustum}[0x1A]$
