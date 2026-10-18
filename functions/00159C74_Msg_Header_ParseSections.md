# `Msg_Header_ParseSections` (0x00159C74)

## 1. Overview
- **Subsystem:** Script / Message Studio Common (MSBT & MSBF)
- **Role:** Parses the 32-byte header of Nintendo Message Studio binary files (`MsgStdBn` and `MsgFlwBn`), extracts encoding and section count, allocates section descriptors, and builds the 16-byte aligned section lookup table.
- **Address:** `0x00159C74`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to MsgContext struct. `*param_1` points to the raw file buffer in memory.
- **Return Value:** `void`.

## 3. Algorithm & Header Specification
1. Traverses header:
   - Offset `+0x0C` (12): Encoding (`0` = UTF-8, `1` = UTF-16LE, `2` = UTF-32). Stored into `*(param_1 + 2)`.
   - Offset `+0x0E` (14): `section_count` (`uint16_t`). Stored into `*(short*)((int)param_1 + 10)`.
   - Offset `+0x12` (18): Total file size (`uint32_t`). Stored into `param_1[1]`.
2. Memory allocation:
   - If `section_count > 0`, allocates descriptor table buffer (`FUN_00159e24()`), saved in `param_1[3]`.
3. Section parsing loop:
   - First section begins at fixed offset `0x20` (32 bytes).
   - Each section in memory is represented as a 16-byte descriptor `piVar4`:
     - `piVar4[0]`: Absolute pointer to section payload data (`*param_1 + uVar3 + 0x10`).
     - `piVar4[1]`..`piVar4[1]+3`: 4-byte FourCC section tag (e.g., `LBL1`, `TXT2`, `ATR1`, `TSY1`, `FLW3`, `FEN1`).
     - `piVar4[2]`: 32-bit section size (`*(int*)(*param_1 + uVar3 + 4)`).
     - `piVar4[3]`: 16-bit reserved / flags (`*(short*)(*param_1 + uVar3 + 8)`).
   - Alignment calculation:
     $$\text{next\_offset} = (\text{offset} + \text{section\_size} + 16 + 15) \ \& \ \sim 15$$
     This guarantees strict 16-byte boundary alignment (`0xFFFFFFF0`) between consecutive sections.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Msg_Header_ParseSections(int *param_1)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  
  iVar2 = 0;
  do {
    iVar5 = iVar2;
    iVar2 = iVar5 + 1;
  } while (iVar5 + 1 < 8);
  *(undefined1 *)(param_1 + 2) = *(undefined1 *)(*param_1 + iVar5 + 5);
  sVar1 = *(short *)(*param_1 + iVar5 + 7);
  *(short *)((int)param_1 + 10) = sVar1;
  iVar2 = 0;
  if (sVar1 != 0) {
    iVar2 = FUN_00159e24();
  }
  param_1[3] = iVar2;
  iVar2 = 0;
  param_1[1] = *(int *)(*param_1 + iVar5 + 0xb);
  uVar3 = 0x20;
  if (*(short *)((int)param_1 + 10) != 0) {
    do {
      piVar4 = (int *)(param_1[3] + iVar2 * 0x10);
      *piVar4 = *param_1 + uVar3 + 0x10;
      iVar2 = iVar2 + 1;
      *(undefined1 *)(piVar4 + 1) = *(undefined1 *)(*param_1 + uVar3);
      *(undefined1 *)((int)piVar4 + 5) = *(undefined1 *)(*param_1 + uVar3 + 1);
      *(undefined1 *)((int)piVar4 + 6) = *(undefined1 *)(*param_1 + uVar3 + 2);
      *(undefined1 *)((int)piVar4 + 7) = *(undefined1 *)(*param_1 + uVar3 + 3);
      iVar5 = *(int *)(*param_1 + uVar3 + 4);
      piVar4[2] = iVar5;
      *(undefined2 *)(piVar4 + 3) = *(undefined2 *)(*param_1 + uVar3 + 8);
      uVar3 = iVar5 + uVar3 + 0x10 + 0xf & 0xfffffff0;
    } while (iVar2 < (int)(uint)*(ushort *)((int)param_1 + 10));
  }
  return;
}
```
