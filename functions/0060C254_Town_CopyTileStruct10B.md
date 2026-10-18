# `Town_CopyTileStruct10B` (0x0060C254)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Copies the 10-byte `TileCollisionNode` structure between memory buffers (4 $\times$ 16-bit words of triangle data + byte 8 collision type + byte 9 elevation/flags).
- **Address:** `0x0060C254`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined2*`): Destination pointer.
- `param_2` (`undefined2*`): Source pointer.

## 3. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_CopyTileStruct10B(undefined2 *param_1,undefined2 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = param_2[3];
  *(undefined1 *)(param_1 + 4) = *(undefined1 *)(param_2 + 4);
  *(undefined1 *)((int)param_1 + 9) = *(undefined1 *)((int)param_2 + 9);
  return;
}
```
