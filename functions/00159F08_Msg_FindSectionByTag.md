# `Msg_FindSectionByTag` (0x00159F08)

## 1. Overview
- **Subsystem:** Script / Message Studio Common (MSBT & MSBF)
- **Role:** Finds the index of a section within the parsed section table by comparing its 4-byte FourCC identifier tag.
- **Address:** `0x00159F08`
- **Status:** `done`

## 2. Arguments
- `param_1` (`MsgContext*`): Parsed context structure pointer.
- `param_2` (`uint32_t`): 4-character FourCC tag (e.g. `'1LBL'`, `'2TXT'`, `'3FLW'`).
- **Return Value:** `uint32_t`: 0-based section index if found, or `0xFFFFFFFF` (-1) if not found.

## 3. Algorithm
1. Reads `section_count` from `*(short*)(param_1 + 10)`.
2. Loops `uVar2` from `0` to `section_count - 1`:
   - Compares 4 bytes at `*(int*)(param_1 + 0x0C) + uVar2 * 16 + 4` with `param_2` using `Msbt_CompareStringExact(tag_ptr, &param_2, 4)`.
   - If match found (`iVar1 != 0`), returns `uVar2`.
3. If loop completes with no match, returns `0xFFFFFFFF`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
uint Msg_FindSectionByTag(int param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (*(short *)(param_1 + 10) != 0) {
    do {
      iVar1 = Msbt_CompareStringExact(*(int *)(param_1 + 0xc) + uVar2 * 0x10 + 4,param_2,4);
      if (iVar1 != 0) {
        return uVar2;
      }
      uVar2 = uVar2 + 1 & 0xffff;
    } while (uVar2 < *(ushort *)(param_1 + 10));
  }
  return 0xffffffff;
}
```
