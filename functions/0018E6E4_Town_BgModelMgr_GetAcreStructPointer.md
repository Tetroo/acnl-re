# `Town_BgModelMgr_GetAcreStructPointer` (0x0018E6E4)

## 1. Overview
- **Subsystem:** Town / BgModelMgr
- **Role:** Returns the runtime memory pointer to the 264-byte (`0x108`) acre data structure for a given `(col, row)` in the master acre grid.
- **Address:** `0x0018E6E4`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int` / `BgModelMgr*`): Base pointer of the Background Model Manager.
- `param_2` (`uint`): Acre column index ($c \in [0 \dots 6]$).
- `param_3` (`uint`): Acre row index ($r \in [0 \dots 6]$).

## 3. Algorithm & Grid Math
- Header offset: `param_1 + 8` (skips vtable/header fields).
- Row stride: `0x738` (**1848 bytes**).
- Column stride: `0x108` (**264 bytes**).
- Mathematical formula:
  $$\text{Ptr}(c, r) = \text{base} + 8 + (r < 7 \,?\, r \times 1848 : 0) + (c < 7 \,?\, c \times 264 : 0)$$
  Note: $7 \times 264 = 1848$ bytes exactly.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Town_BgModelMgr_GetAcreStructPointer(int param_1,uint param_2,uint param_3)

{
  param_1 = param_1 + 8;
  if (param_3 < 7) {
    param_1 = param_1 + param_3 * 0x738;
  }
  if (param_2 < 7) {
    param_1 = param_1 + param_2 * 0x108;
  }
  return param_1;
}
```
