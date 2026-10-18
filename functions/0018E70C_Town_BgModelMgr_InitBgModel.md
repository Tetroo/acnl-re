# `Town_BgModelMgr_InitBgModel` (0x0018E70C)

## 1. Overview
- **Subsystem:** Town / BgModelMgr
- **Role:** Registers the Background Model Manager (`"BgModelMgr"`) with the global scene model registrar.
- **Address:** `0x0018E70C`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined4`): Context handle.
- `param_2` (`int`): Model object handle (guards against null).
- `param_3` (`undefined4`): Flags / layer index.

## 3. Algorithm
If `param_2 != 0`, sets `local_c = "BgModelMgr"` and dispatches registration via `FUN_003175c8(param_1, param_3, param_2, &local_10, 1, 0)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_BgModelMgr_InitBgModel(undefined4 param_1,int param_2,undefined4 param_3)

{
  undefined *local_10;
  char *local_c;
  
  if (param_2 != 0) {
    local_c = "BgModelMgr";
    local_10 = &DAT_00903678;
    FUN_003175c8(param_1,param_3,param_2,&local_10,1,0);
  }
  return;
}
```
