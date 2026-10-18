# `Town_GetTileTriangleVertices` (0x006A8354)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Evaluates an arbitrary world position $(X, Z)$, converts it to acre and tile coordinates, identifies the active sub-triangle quadrant (North, West, South, or East) via diagonal bisectors, and unpackages the 3D vertices $(P_0, P_1, P_2)$ for continuous surface interpolation.
- **Address:** `0x006A8354`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Acre collision block base address (contains tile grid at `+0x1C`).
- `param_2`, `param_3`, `param_4`: Output vertex coordinate buffers.
- `param_5` (`float*`): Query world position `float[3]` $\{X, Y, Z\}$.

## 3. Quad Sub-Triangle Selection Logic
Given relative offset from tile center $(dx, dz)$ where $dx = X - X_{\text{center}}$, $dz = Z - Z_{\text{center}}$:

```
            dz - dx <= 0         |        dz - dx > 0
---------------------------------+---------------------------------
dx + dz <= 0: North Triangle (0) | West Triangle (1)
dx + dz > 0:  East Triangle (3)  | South Triangle (2)
```

- **Tile Memory Addressing:**
  $$\text{NodeOffset} = \text{param\_1} + 0x1C + (\text{tileZ} \& 0xF) \times 0xA0 + (\text{tileX} \& 0xF) \times 10$$
  - `0xA0` = **160 bytes per row** ($16 \text{ tiles} \times 10 \text{ bytes}$).
  - `10` = **10 bytes per tile node**.
  - `0x1C` = array offset in acre block.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_GetTileTriangleVertices
               (int param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
               float *param_5)

{
  uint uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint in_fpscr;
  uint uVar7;
  undefined4 uVar8;
  float fVar9;
  uint local_74;
  undefined *local_70;
  int local_6c;
  undefined4 local_68;
  int local_64;
  undefined *local_60;
  int local_5c;
  undefined4 local_58;
  int local_54;
  undefined *local_50;
  int local_4c;
  undefined4 local_48;
  int local_44;
  uint local_40;
  undefined4 local_3c;
  undefined4 local_38;
  float local_34 [2];
  float local_2c;
  
  local_3c = 0;
  local_38 = 0;
  local_74 = 0;
  local_40 = 0;
  Town_WorldPosToAcreAndTileCoords(&local_3c,&local_38,&local_74,&local_40,param_5);
  iVar5 = FUN_0057ac84(local_74,local_40);
  if (iVar5 != 0) {
    FUN_003071a8(local_34,local_3c,local_38,local_74,local_40);
    uVar4 = local_40;
    uVar3 = local_74;
    local_70 = &DAT_009050c4;
    local_60 = &DAT_009050c4;
    local_50 = &DAT_009050c4;
    fVar9 = (param_5[2] - local_2c) - (*param_5 - local_34[0]);
    if ((*param_5 - local_34[0]) + (param_5[2] - local_2c) <= 0.0) {
      uVar1 = in_fpscr & 0xfffffff | (uint)(fVar9 < 0.0) << 0x1f | (uint)(fVar9 == 0.0) << 0x1e;
      uVar7 = uVar1 | (uint)NAN(fVar9) << 0x1c;
      bVar2 = (byte)(uVar1 >> 0x18);
      if ((bool)(bVar2 >> 6 & 1) || bVar2 >> 7 != ((byte)(uVar7 >> 0x1c) & 1)) {
        Town_UnpackNorthTriangle
                  (param_1 + (local_40 & 0xf) * 0xa0 + (local_74 & 0xf) * 10 + 0x1c,&local_70);
        iVar5 = uVar3 * 0x20 + *(int *)(param_1 + 8) + 0x10;
        local_6c = local_6c + iVar5;
        iVar6 = uVar4 * 0x20 + *(int *)(param_1 + 0xc) + 0x10;
        local_64 = local_64 + iVar6;
        local_5c = local_5c + iVar5;
        local_54 = local_54 + iVar6;
        local_4c = iVar5 + local_4c;
        local_44 = local_44 + iVar6;
      }
      else {
        Town_UnpackWestTriangle(param_1 + (local_40 & 0xf) * 0xa0 + (local_74 & 0xf) * 10 + 0x1c);
        iVar5 = uVar3 * 0x20 + *(int *)(param_1 + 8) + 0x10;
        local_6c = local_6c + iVar5;
        iVar6 = uVar4 * 0x20 + *(int *)(param_1 + 0xc) + 0x10;
        local_64 = local_64 + iVar6;
        local_5c = local_5c + iVar5;
        local_54 = local_54 + iVar6;
        local_4c = iVar5 + local_4c;
        local_44 = local_44 + iVar6;
      }
    }
    else {
      uVar1 = in_fpscr & 0xfffffff | (uint)(fVar9 < 0.0) << 0x1f | (uint)(fVar9 == 0.0) << 0x1e;
      uVar7 = uVar1 | (uint)NAN(fVar9) << 0x1c;
      bVar2 = (byte)(uVar1 >> 0x18);
      if ((bool)(bVar2 >> 6 & 1) || bVar2 >> 7 != ((byte)(uVar7 >> 0x1c) & 1)) {
        Town_UnpackEastTriangle
                  (param_1 + (local_40 & 0xf) * 0xa0 + (local_74 & 0xf) * 10 + 0x1c,&local_70);
        iVar5 = uVar3 * 0x20 + *(int *)(param_1 + 8) + 0x10;
        local_6c = local_6c + iVar5;
        iVar6 = uVar4 * 0x20 + *(int *)(param_1 + 0xc) + 0x10;
        local_64 = local_64 + iVar6;
        local_5c = local_5c + iVar5;
        local_54 = local_54 + iVar6;
        local_4c = iVar5 + local_4c;
        local_44 = local_44 + iVar6;
      }
      else {
        Town_UnpackSouthTriangle();
        iVar5 = uVar3 * 0x20 + *(int *)(param_1 + 8) + 0x10;
        local_6c = local_6c + iVar5;
        iVar6 = uVar4 * 0x20 + *(int *)(param_1 + 0xc) + 0x10;
        local_64 = local_64 + iVar6;
        local_5c = local_5c + iVar5;
        local_54 = local_54 + iVar6;
        local_4c = iVar5 + local_4c;
        local_44 = local_44 + iVar6;
      }
    }
  }
  return;
}
```
