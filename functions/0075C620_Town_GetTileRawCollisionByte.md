# `Town_GetTileRawCollisionByte` (0x0075C620)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Extracts the raw material/collision type byte from a specific `(tileX, tileZ)` in an acre collision block.
- **Address:** `0x0075C620`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to acre collision block.
- `param_2` (`uint`): Tile X ($0 \dots 15$).
- `param_3` (`uint`): Tile Z ($0 \dots 15$).
- **Return Value:** Raw collision attribute byte.

## 3. Memory Offset Formula
$$\text{Offset} = \text{param\_1} + 0x24 + (\text{tileZ} \& 0xF) \times 0xA0 + (\text{tileX} \& 0xF) \times 10$$
*(Note: Array starts at `+0x1C`, collision byte is at `+0x08`, $0x1C + 8 = 0x24$. Row stride is $0xA0$ = 160 bytes).*

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 Town_GetTileRawCollisionByte(int param_1,uint param_2,uint param_3)

{
  return *(undefined1 *)(param_1 + (param_3 & 0xf) * 0xa0 + (param_2 & 0xf) * 10 + 0x24);
}
```
