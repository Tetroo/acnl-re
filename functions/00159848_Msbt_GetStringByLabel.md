# `Msbt_GetStringByLabel` (0x00159848)

## 1. Overview
- **Subsystem:** Script / Message Studio Text (MSBT)
- **Role:** High-level lookup function that combines hash-based label searching in the `LBL1` section and offset indexing in the `TXT2` section, returning a direct pointer to the UTF-16LE dialogue string.
- **Address:** `0x00159848`
- **Status:** `done`

## 2. Arguments
- `param_1` (`MsbtContext**`): Pointer to container holding the parsed MSBT context.
- `param_2` (`const char*`): Null-terminated ASCII label string.
- **Return Value:** `const char16_t*` (`int`): Direct pointer to UTF-16LE string data in the TXT2 section, or `0` if label not found.

## 3. Algorithm
1. Extracts `MsbtContext* iVar1 = *param_1`.
2. Calls `Msbt_FindStringIndexByLabel(iVar1, param_2)` to resolve string index.
3. If `index < 0`, returns `0` (nullptr).
4. Verifies `TXT2` section is present (`*(int*)(iVar1 + 0x14) != -1`).
5. Accesses `TXT2` section payload `piVar5`, bounds-checks `index < *piVar5`.
6. Returns pointer: `(int)piVar5 + piVar5[index + 1]`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Msbt_GetStringByLabel(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  iVar1 = *param_1;
  iVar2 = Msbt_FindStringIndexByLabel();
  if (iVar2 < 0) {
    iVar3 = 0;
  }
  else {
    iVar4 = *(int *)(iVar1 + 0x14);
    iVar3 = 0;
    if ((iVar4 != -1) && (piVar5 = *(int **)(*(int *)(iVar1 + 0xc) + iVar4 * 0x10), iVar2 < *piVar5)
       ) {
      iVar3 = piVar5[iVar2 + 1] + (int)piVar5;
    }
  }
  return iVar3;
}
```
