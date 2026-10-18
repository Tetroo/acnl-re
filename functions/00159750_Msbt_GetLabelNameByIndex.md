# `Msbt_GetLabelNameByIndex` (0x00159750)

## 1. Overview
- **Subsystem:** Script / Message Studio Text (MSBT)
- **Role:** Performs reverse lookup in the `LBL1` section, locating the ASCII label string corresponding to a given 32-bit string index.
- **Address:** `0x00159750`
- **Status:** `done`

## 2. Arguments
- `param_1` (`MsbtContext**`): Pointer to container holding the parsed MSBT context.
- `param_2` (`int`): Target string index to look up.
- `param_3` (`char*`): Output buffer to receive null-terminated ASCII label string.
- **Return Value:** `uint32_t`: `1` if found and copied, `0` if index does not exist in LBL1.

## 3. Algorithm & Binary Traversal
1. Resolves `LBL1` section descriptor from `*param_1 + 0x0C` at index `*(int*)(*param_1 + 0x10)`.
2. Base pointer `piVar2` points to `LBL1` data.
3. Computes offset past the bucket array: `uVar1 = *piVar2 * 8 + 4` (`bucket_count * 8 + 4`).
4. Iterates through label records in the section payload:
   - Bounds check: `if ((uint)puVar3[2] <= uVar1) return 0;` (section size).
   - Reads 1-byte label length `uVar4 = *(byte*)((int)piVar2 + uVar1)`.
   - Reads 32-bit index located right after the string: `*(int*)((int)piVar2 + uVar4 + 1 + uVar1)`.
   - If index matches `param_2`:
     - Copies `uVar4` bytes from `(int)piVar2 + uVar1 + 1` into `param_3` via `memcpy` (`FUN_00159ec4`).
     - Appends null terminator: `*(char*)(param_3 + uVar4) = '\0'`.
     - Returns `1`.
   - Advances offset: `uVar1 += uVar4 + 5` (1 byte length + chars + 4 bytes index).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Msbt_GetLabelNameByIndex(int *param_1,int param_2,int param_3)

{
  uint uVar1;
  int *piVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  puVar3 = (undefined4 *)(*(int *)(*param_1 + 0xc) + *(int *)(*param_1 + 0x10) * 0x10);
  piVar2 = (int *)*puVar3;
  uVar1 = *piVar2 * 8 + 4;
  while( true ) {
    if ((uint)puVar3[2] <= uVar1) {
      return 0;
    }
    uVar4 = (uint)*(byte *)((int)piVar2 + uVar1);
    if (*(int *)((int)piVar2 + uVar4 + 1 + uVar1) == param_2) break;
    uVar1 = uVar1 + uVar4 + 5;
  }
  FUN_00159ec4(param_3,(int)piVar2 + uVar1 + 1,uVar4);
  *(undefined1 *)(param_3 + uVar4) = 0;
  return 1;
}
```
