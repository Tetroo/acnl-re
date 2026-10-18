# `Town_IsTileFlat` (0x0075C8A0)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Checks whether a tile is completely horizontal/flat (returns 1) or has slopes/ramps (returns 0).
- **Address:** `0x0075C8A0`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int` / `TileCollisionNode*`): Pointer to 10-byte tile node.
- **Return Value:** `uint` (1 if flat, 0 if slope/ramp).

## 3. Bitfield Extraction
- Tests bit 6 of byte 9 (`flags`):
  $$\text{IsFlat} = \frac{*(\text{uint8\_t}*)(\text{node} + 9) \& 0x40}{64}$$

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
uint Town_IsTileFlat(int param_1)

{
  return (*(byte *)(param_1 + 9) & 0x40) >> 6;
}
```
