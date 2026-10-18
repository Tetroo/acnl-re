# `Msbt_GetStringByIndex` (0x00159804)

## 1. Overview
- **Subsystem:** Script / Message Studio Text (MSBT)
- **Role:** Retrieves a pointer to the UTF-16LE text string within the `TXT2` section by its 0-based string index.
- **Address:** `0x00159804`
- **Status:** `done`

## 2. Arguments
- `param_1` (`MsbtContext**`): Pointer to container holding pointer to MSBT context.
- `param_2` (`int`): 0-based string index.
- **Return Value:** `const char16_t*` (`int`): Absolute pointer to UTF-16LE string data, or `0` (nullptr) if index out of range or TXT2 missing.

## 3. Algorithm & Offset Mechanics
1. Fetches cached `TXT2` section index from `*(int*)(*param_1 + 0x14)`.
2. Validates `TXT2` is present (`iVar2 != -1`).
3. Resolves pointer to `TXT2` section data payload:
   `piVar1 = *(int**)(*(int*)(*param_1 + 0x0C) + iVar2 * 16)`.
4. Reads total string count at `*piVar1`.
5. Bounds check: `if (param_2 < *piVar1)`.
6. String offset array starts at `piVar1 + 1` (index 0 is at `piVar1[1]`, index `N` at `piVar1[N + 1]`).
7. Returns absolute address: `(int)piVar1 + piVar1[param_2 + 1]`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Msbt_GetStringByIndex(int *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)(*param_1 + 0x14);
  if ((iVar2 != -1) &&
     (piVar1 = *(int **)(*(int *)(*param_1 + 0xc) + iVar2 * 0x10), param_2 < *piVar1)) {
    return (int)piVar1 + piVar1[param_2 + 1];
  }
  return 0;
}
```
