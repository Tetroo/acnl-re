# `Font_ResFont_GetTextureSheetArraySize` (0x004D7F10)

## 1. Overview
- **Subsystem:** UI / Font Engine (`nw::font::ResFont`)
- **Role:** Locates the Texture Glyph (`TGLP` / `0x504C4754`) section inside a BCFNT file and computes the memory allocation size required for texture sheet descriptors (`sheet_count * 20` bytes).
- **Address:** `0x004D7F10`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to loaded BCFNT binary file buffer.
- **Return Value:** `int`: Byte size of the texture sheet descriptor array (`sheet_count * 0x14`), or `0` if TGLP section is not found or file is invalid.

## 3. Algorithm & Section Inspection
1. Validates BCFNT header:
   - If `*param_1 != 0x554E4643` (`'CFNU'`), verifies `'CFNT'` signature via `FUN_0048a2d0`.
2. Reads section count `uVar2 = *(ushort*)(param_1 + 4)`.
3. Sets target FourCC tag `0x504C4754` (`'TGLP'`).
4. Iterates across sections:
   - Checks FourCC tag at `*param_1`.
   - If match found:
     - Reads 16-bit sheet count at `*(ushort*)(param_1 + 4)`.
     - Multiplies by descriptor stride `0x14` (20 bytes):
       $$\text{size} = \text{sheet\_count} \times 20$$
     - Returns computed size.
   - Advances section pointer by `param_1[1]` (section size).
5. If section is not found, returns `0`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Font_ResFont_GetTextureSheetArraySize(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  int extraout_r3;
  
  if ((*param_1 != 0x554e4643) &&
     (iVar1 = FUN_0048a2d0(param_1,0x544e4643,0x3000000,2), param_4 = extraout_r3, iVar1 == 0)) {
    return 0;
  }
  uVar2 = (uint)*(ushort *)(param_1 + 4);
  iVar1 = 0;
  if (uVar2 != 0) {
    param_4 = 0x504c4754;
  }
  param_1 = (int *)((uint)*(ushort *)((int)param_1 + 6) + (int)param_1);
  if (uVar2 != 0) {
    do {
      if (*param_1 == param_4) {
        if (param_1 == (int *)0xfffffff8) {
          return 0;
        }
        return (uint)*(ushort *)(param_1 + 4) * 0x14;
      }
      iVar1 = iVar1 + 1;
      param_1 = (int *)((int)param_1 + param_1[1]);
    } while (iVar1 < (int)uVar2);
  }
  return 0;
}
```
