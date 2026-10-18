# Town_GetGroundHeightAtWorldPos (0x006C5320)

## Overview
`Town_GetGroundHeightAtWorldPos` is the primary terrain elevation query function in *Animal Crossing: New Leaf*. It evaluates the exact 3D ground height ($Y$) at an arbitrary world position $(X, Z)$ across the 42-acre town.

- **Address:** `0x006C5320`
- **Subsystem:** `Town` / `Physics`
- **Source Target:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)
- **Status:** `done` (Byte-Exact & Fully Grounded via Ghidra)

---

## Function Signature & Parameters

```c
float Town_GetGroundHeightAtWorldPos(float *worldPos, void *fieldContext);
```

- `worldPos` (`r0` / `param_1`): Pointer to 3D query position `float[3]` $\{X, Y, Z\}$.
- `fieldContext` (`r1` / `param_2`): Pointer to active town field / world context manager.
- **Return Value** (`s0`): Ground elevation height $Y$ as single-precision floating point.

---

## Decompiled Implementation (Ghidra 12.1.3 MCP)

```c
undefined4 Town_GetGroundHeightAtWorldPos(undefined4 param_1, undefined4 param_2)
{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined4 uVar5;
  uint in_fpscr;
  undefined4 local_a84;
  undefined4 local_a80;
  undefined4 local_a7c;
  undefined4 local_a78 [644];
  undefined4 local_68;
  undefined4 local_64;
  int local_60;
  int local_5c;
  undefined1 auStack_58 [12];
  undefined1 auStack_4c [12];
  undefined1 auStack_40 [24];
  
  iVar2 = FUN_002fe85c(param_2);
  if (iVar2 != 0) {
    local_60 = 0;
    local_68 = 0;
    local_64 = 0;
    local_5c = 0;
    Town_WorldPosToAcreAndTileCoords(&local_68, &local_64, &local_60, &local_5c, param_1);
    iVar3 = Town_GetTileCollisionType(local_68, local_64, local_60, local_5c, param_2);
    if ((((iVar3 == 2 || iVar3 == 0xf8) || (iVar3 == 4 || iVar3 == 3)) ||
        (iVar3 == 0xa2 || iVar3 == 0xa3)) || (iVar3 == 0xa4 || iVar3 == 0xa5)) {
      local_a84 = 0;
      local_a80 = 0;
      local_a7c = 0;
      local_a78[0] = 0;
      Town_WorldPosToAcreAndTileCoords(&local_a84, &local_a80, &local_a7c, local_a78, param_1);
      uVar5 = Town_InterpolateRampElevation(local_a84, local_a80, local_a7c, local_a78[0], param_2);
      return uVar5;
    }
    puVar4 = (undefined2 *)FUN_00317184(iVar2, local_68, local_64);
    if (puVar4 != (undefined2 *)0x0) {
      uVar1 = *puVar4;
      uVar5 = FUN_003044c8();
      iVar2 = Town_GetAcreJmpDataPointer(uVar5, uVar1);
      if (iVar2 != 0) {
        iVar3 = Town_IsTileFlat(iVar2 + local_5c * 0xa0 + local_60 * 10);
        if (iVar3 != 0) {
          uVar5 = Town_GetTileCorner0Height(iVar2 + local_5c * 0xa0 + local_60 * 10);
          uVar5 = VectorSignedToFloat(uVar5, (byte)(in_fpscr >> 0x16) & 3);
          return uVar5;
        }
        FUN_006a887c(&local_a84);
        FUN_006a87e8(&local_a84, local_68, local_64);
        FUN_006a833c(&local_a84, iVar2, 0xa00);
        Town_GetTileTriangleVertices(&local_a84, auStack_58, auStack_4c, auStack_40, param_1);
        uVar5 = Town_CalculateTrianglePlaneHeight(param_1, auStack_58, auStack_4c, auStack_40);
        FUN_006a88c4(&local_a84);
        return uVar5;
      }
    }
  }
  return 0;
}
```

---

## Detailed Algorithm Breakdown

1. **Acre and Tile Coordinate Resolution (`Town_WorldPosToAcreAndTileCoords` 0x006A5A34):**
   - Acre Column: $c = \lfloor X / 512.0f \rfloor$
   - Acre Row: $r = \lfloor Z / 512.0f \rfloor$
   - Tile Column: $X_{\text{tile}} = \lfloor X / 32.0f \rfloor \pmod{16}$
   - Tile Row: $Z_{\text{tile}} = \lfloor Z / 32.0f \rfloor \pmod{16}$

2. **Special Ramp Collision Branch:**
   - If collision type byte equals `0x02, 0xF8, 0x04, 0x03, 0xA2, 0xA3, 0xA4, 0xA5` (staircases and constructed ramps), delegates to `Town_InterpolateRampElevation` (`0x006C6628`).

3. **Tile Height Evaluation:**
   - Resolves pointer to 2,560-byte acre block in `Bg/Data/grd_jmp.bin` via `Town_GetAcreJmpDataPointer` (`0x001C1FF4`):
     $$\text{tilePtr} = \text{acreBase} + Z_{\text{tile}} \times 160 + X_{\text{tile}} \times 10$$
   - **Flat Tile Check (`Town_IsTileFlat` 0x0075C8A0):** Checks bit 6 (`0x40`) of byte 9. If set, returns $\text{corner}_0 \text{ height} = (*\text{tilePtr} \& 0x1F) \ll 3$ converted to float.
   - **Sloped Tile (Triangle Plane Solve 0x006A8354 & 0x006F5840):**
     - Evaluates sub-tile diagonals $dx + dz$ and $dz - dx$ to select Triangle 0 (North), 1 (West), 2 (South), or 3 (East).
     - Unpacks triangle vertices $P_0, P_1, P_2$.
     - Computes normal $\vec{N} = (P_1 - P_0) \times (P_2 - P_1)$.
     - Evaluates plane equation:
       $$Y = P_{0,y} - \frac{N_x (X - P_{0,x}) + N_z (Z - P_{0,z})}{N_y}$$
