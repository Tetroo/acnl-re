# `Town_GetTileElevationLevel` (0x0075C834)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Returns the base macro elevation tier (0..3) for a given tile node.
- **Address:** `0x0075C834`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int` / `TileCollisionNode*`): Pointer to 10-byte tile node.
- **Return Value:** `byte` ($0 \dots 3$):
  - Tier 0: Beach ($Y \approx 80.0$)
  - Tier 1: Lower Town ($Y \approx 112.0$)
  - Tier 2: Upper Town ($Y \approx 144.0$)
  - Tier 3: Railroad / Cliff Top ($Y \approx 176.0$)

## 3. Bitfield Extraction
- Extracts bits `[1:0]` of byte 9 (`flags`):
  $$\text{ElevationTier} = *(\text{uint8\_t}*)(\text{node} + 9) \& 0x03$$

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
byte Town_GetTileElevationLevel(int param_1)

{
  return *(byte *)(param_1 + 9) & 3;
}
```
