# `Save_InitPublicWorksBlock` (0x002EBD84)

## 1. Overview
- **Subsystem:** Save / Public Works Projects (PWP)
- **Role:** Initializes the Town Public Works Projects savefile block in `garden_plus.dat` across 4 slots with a stride of `0x1228` (4,648 bytes) each, invoking `PWP_InitSaveBlock`.
- **Address:** `0x002EBD84`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base address of Public Works Projects save data block.
- **Return Value:** `void`.

## 3. Algorithm & PWP Block Stride
Iterates 4 times (`uVar1 = 0..3`):
- Computes slot pointer: `param_1 + uVar1 * 0x1228` (4,648 bytes per slot).
- Calls `PWP_InitSaveBlock(slot_ptr, slot_index)`.
Total memory footprint: $4 \times 4648 = 18592$ bytes.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Save_InitPublicWorksBlock(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    PWP_InitSaveBlock(param_1 + uVar1 * 0x1228,uVar1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}
```
