# `Town_UnpackSouthTriangle` (0x0075C6BC)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Unpacks Triangle 2 (South quadrant) of a tile node from packed 16-bit word `south` at `+0x04`. Generates 3D vertices $P_0$ (Center), $P_1$ (SW corner), $P_2$ (SE corner).
- **Address:** `0x0075C6BC`
- **Status:** `done`

## 2. Bitfield Extraction & Vertex Math
- Packed word `*(param_1 + 4)` (`south` at `+0x04`):
  - $P_0$ (Center): $X = 0$, $Y = (*\text{word} \& 0x1F) \ll 3$, $Z = 0$.
  - $P_1$ (SW corner): $X = -16$, $Y = (*\text{word} \& 0x3E0) \gg 2$, $Z = +16$.
  - $P_2$ (SE corner): $X = +16$, $Y = (*\text{word} \& 0x7C00) \gg 7$, $Z = +16$.

## 3. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_UnpackSouthTriangle(int param_1,int param_2)

{
  *(undefined4 *)(param_2 + 4) = 0;
  *(uint *)(param_2 + 8) = (*(ushort *)(param_1 + 4) & 0x1f) << 3;
  *(undefined4 *)(param_2 + 0xc) = 0;
  *(undefined4 *)(param_2 + 0x14) = 0xfffffff0;
  *(uint *)(param_2 + 0x18) = (*(ushort *)(param_1 + 4) & 0x3e0) >> 2;
  *(undefined4 *)(param_2 + 0x1c) = 0x10;
  *(undefined4 *)(param_2 + 0x24) = 0x10;
  *(uint *)(param_2 + 0x28) = (*(ushort *)(param_1 + 4) & 0x7c00) >> 7;
  *(undefined4 *)(param_2 + 0x2c) = 0x10;
  return;
}
```
