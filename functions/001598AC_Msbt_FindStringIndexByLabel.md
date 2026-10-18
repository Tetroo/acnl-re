# `Msbt_FindStringIndexByLabel` (0x001598AC)

## 1. Overview
- **Subsystem:** Script / Message Studio Text (MSBT)
- **Role:** Finds the 32-bit string index associated with a string label inside the `LBL1` section hash table.
- **Address:** `0x001598AC`
- **Status:** `done`

## 2. Arguments
- `param_1` (`MsbtContext*`): Pointer to parsed MSBT context structure.
- `param_2` (`const char*`): Target label key string to find.
- **Return Value:** `uint32_t`: 0-based string index on success, `0xFFFFFFFE` (-2) if LBL1 section missing, `0xFFFFFFFF` (-1) if label not found.

## 3. Algorithm & Binary Layout
1. Checks section index of `LBL1` at `param_1 + 0x10`. If `-1`, returns `0xFFFFFFFE`.
2. Computes string length `len = strlen(param_2)`.
3. Resolves section record from section array `param_1 + 0x0C` at offset `param_1[0x10] * 16`.
4. Reads `bucket_count` at `*(uint32_t*)(section_data)`.
5. Computes bucket index via `Msbt_CalculateLabelHash(param_2, bucket_count)`.
6. Reads bucket slot at `section_data + bucket_index * 8 + 4`:
   - `count` = `*(uint32_t*)(section_data + bucket_index * 8 + 4)`
   - `offset` = `*(uint32_t*)(section_data + bucket_index * 8 + 8)`
7. Iterates through the `count` label entries in the bucket:
   - Label entry header: 1-byte length `uVar6`.
   - Compares string using `Msbt_CompareStringExact(param_2, section_data + offset + 1, uVar6)`.
   - If matching, returns 32-bit string index located immediately after the label string: `*(uint32_t*)(section_data + offset + 1 + uVar6)`.
   - Advances offset: `offset += uVar6 + 5` (1 byte length + string chars + 4 bytes index).
8. If no match in bucket, returns `0xFFFFFFFF`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Msbt_FindStringIndexByLabel(int param_1,char *param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int *piVar7;
  uint uVar8;
  
  uVar4 = 0;
  if (*(int *)(param_1 + 0x10) == -1) {
    return 0xfffffffe;
  }
  cVar1 = *param_2;
  while (cVar1 != '\0') {
    uVar4 = uVar4 + 1;
    cVar1 = param_2[uVar4];
  }
  piVar7 = (int *)(*(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x10) * 0x10);
  uVar2 = Msbt_CalculateLabelHash(param_2,*(uint *)*piVar7);
  uVar8 = *(uint *)(*piVar7 + uVar2 * 8 + 4);
  iVar5 = *(int *)(*piVar7 + uVar2 * 8 + 8);
  uVar2 = 0;
  if (uVar8 != 0) {
    do {
      uVar6 = (uint)*(byte *)(*piVar7 + iVar5);
      if ((uVar6 == uVar4) && (iVar3 = FUN_00159e34(param_2,iVar5 + 1 + *piVar7,uVar6), iVar3 != 0))
      {
        return *(undefined4 *)(*piVar7 + iVar5 + uVar6 + 1);
      }
      uVar2 = uVar2 + 1;
      iVar5 = iVar5 + uVar6 + 5;
    } while (uVar2 < uVar8);
  }
  return 0xffffffff;
}
```
