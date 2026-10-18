# `Font_ResFontBase_SetResourcePointers` (0x004D7158)

## 1. Overview
- **Subsystem:** UI / Font Engine (`nw::font::ResFontBase`)
- **Role:** Binds the in-memory unpacked BCFNT file pointer and resource context pointer into a `nw::font::ResFontBase` structure.
- **Address:** `0x004D7158`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer of `ResFontBase` instance.
- `param_2` (`undefined4`): Pointer to BCFNT binary file header in memory. Stored at `param_1 + 4`.
- `param_3` (`undefined4`): Font resource context descriptor pointer. Stored at `param_1 + 8`.
- **Return Value:** `void`.

## 3. Algorithm
Stores the two pointer arguments into instance offsets `+0x04` and `+0x08`:
- `*(int*)(param_1 + 4) = param_2`
- `*(int*)(param_1 + 8) = param_3`

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Font_ResFontBase_SetResourcePointers(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 4) = param_2;
  *(undefined4 *)(param_1 + 8) = param_3;
  return;
}
```
