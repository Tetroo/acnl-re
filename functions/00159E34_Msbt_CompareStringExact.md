# `Msbt_CompareStringExact` (0x00159E34)

## 1. Overview
- **Subsystem:** Script / Message Studio Common (MSBT & MSBF)
- **Role:** Fast exact-length buffer/string equality comparator used across Message Studio for label matching and FourCC tag verification.
- **Address:** `0x00159E34`
- **Status:** `done`

## 2. Arguments
- `param_1` (`const char*`): Source buffer 1.
- `param_2` (`const char*`): Source buffer 2.
- `param_3` (`uint32_t`): Number of bytes to compare.
- **Return Value:** `1` if buffers are byte-for-byte identical, `0` if differing.

## 3. Algorithm
- If `param_3` is odd, performs a 1-byte comparison first (`param_3 & 1`).
- Then compares in 2-byte pairs using loop unrolling for ARM efficiency.
- Returns `1` if all bytes match, or `0` on the first mismatch.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Msbt_CompareStringExact(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  
  if ((int)param_3 < 1) {
    uVar1 = 0;
  }
  else {
    uVar1 = param_3 & 1;
    iVar2 = 0;
    if (uVar1 != 0) {
      do {
        if (*(char *)(param_1 + iVar2) != *(char *)(param_2 + iVar2)) {
          return 0;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < (int)uVar1);
    }
  }
  while( true ) {
    if ((int)param_3 <= (int)uVar1) {
      return 1;
    }
    if ((*(char *)(param_1 + uVar1) != *(char *)(param_2 + uVar1)) ||
       (*(char *)(param_1 + uVar1 + 1) != *(char *)(param_2 + uVar1 + 1))) break;
    uVar1 = uVar1 + 2;
  }
  return 0;
}
```
