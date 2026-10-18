# `Town_LoadIdrJmp` (0x001C1E7C)

## 1. Overview
- **Subsystem:** Town / Indoor Housing
- **Role:** Loads the master indoor room height and collision map `Bg/Data/idr_jmp.bin` (245,760 bytes, 96 rooms $\times$ 2,560 bytes) from RomFS.
- **Address:** `0x001C1E7C`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int` / `FieldContext*`): Active field context pointer.
- `param_2` (`undefined4`): Resource allocator handle.
- **Return Value:** 1 on success, 0 on failure.

## 3. Algorithm
If indoor buffer `*(int*)(param_1 + 0x1BC) == 0`:
- Sets target path: `"Bg/Data/idr_jmp.bin"`.
- Sets archive dictionary pointer: `local_10 = &DAT_00903678`.
- Dispatches async loader: `FUN_00569af0(param_1 + 0xEC, &local_10, param_2, 4)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Town_LoadIdrJmp(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined *local_10;
  char *local_c;
  
  if (*(int *)(param_1 + 0x1bc) == 0) {
    local_c = "Bg/Data/idr_jmp.bin";
    local_10 = &DAT_00903678;
    iVar1 = FUN_00569af0(param_1 + 0xec,&local_10,param_2,4);
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}
```
