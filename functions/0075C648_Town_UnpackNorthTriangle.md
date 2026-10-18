# `Town_UnpackNorthTriangle` (0x0075C648)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Unpacks Triangle 0 (North quadrant) of a tile node from packed 16-bit word `north`. Generates 3D vertices $P_0$ (Center), $P_1$ (NE corner), $P_2$ (NW corner).
- **Address:** `0x0075C648`
- **Status:** `done`

## 2. Bitfield Extraction & Vertex Math
- Packed word `*param_1` (`north` at `+0x00`):
  - $P_0$ (Center): $X = 0$, $Y = (*\text{word} \& 0x1F) \ll 3$, $Z = 0$.
  - $P_1$ (NE corner): $X = +16$, $Y = (*\text{word} \& 0x3E0) \gg 2$, $Z = -16$.
  - $P_2$ (NW corner): $X = -16$, $Y = (*\text{word} \& 0x7C00) \gg 7$, $Z = -16$.

## 3. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_UnpackNorthTriangle(ushort *param_1,int param_2)

{
  *(undefined4 *)(param_2 + 4) = 0;
  *(uint *)(param_2 + 8) = (*param_1 & 0x1f) << 3;
  *(undefined4 *)(param_2 + 0xc) = 0;
  *(undefined4 *)(param_2 + 0x14) = 0x10;
  *(uint *)(param_2 + 0x18) = (*param_1 & 0x3e0) >> 2;
  *(undefined4 *)(param_2 + 0x1c) = 0xfffffff0;
  *(undefined4 *)(param_2 + 0x24) = 0xfffffff0;
  *(uint *)(param_2 + 0x28) = (*param_1 & 0x7c00) >> 7;
  *(undefined4 *)(param_2 + 0x2c) = 0xfffffff0;
  return;
}
```
