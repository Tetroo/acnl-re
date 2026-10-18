# `Town_LoadGrdJmp` (0x001C1EE0)

## 1. Overview
- **Subsystem:** Town / Terrain Physics
- **Role:** Loads the master outdoor acre height and collision map `Bg/Data/grd_jmp.bin` (678,400 bytes, 265 acres $\times$ 2,560 bytes) from RomFS via the resource subsystem.
- **Address:** `0x001C1EE0`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined4` / `FieldContext*`): Active field context pointer.
- **Return Value:** 1 on success, 0 on failure.

## 3. Algorithm
If global resource context `DAT_00951c48 != 0`:
- Sets target path: `"Bg/Data/grd_jmp.bin"`.
- Sets archive dictionary pointer: `local_10 = &DAT_00903678`.
- Dispatches async loader: `FUN_005699cc(param_1, &local_10, DAT_00951c48, 4)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Town_LoadGrdJmp(undefined4 param_1)

{
  undefined4 uVar1;
  undefined *local_10;
  char *local_c;
  
  uVar1 = 1;
  if (DAT_00951c48 != 0) {
    local_c = "Bg/Data/grd_jmp.bin";
    local_10 = &DAT_00903678;
    uVar1 = FUN_005699cc(param_1,&local_10,DAT_00951c48,4);
  }
  return uVar1;
}
```
