# `Town_BgModelMgr_LoadAcreModelBcres` (0x0018E768)

## 1. Overview
- **Subsystem:** Town / BgModelMgr (Background Model Management)
- **Role:** Loads the authentic 3D `.bcres` acre model file for a given acre cell in the town grid.
- **Address:** `0x0018E768`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int` / `BgModelMgr*`): Pointer to the Background Model Manager instance.
- `param_2` (`uint`): Acre column coordinate ($c \in [0 \dots 6]$).
- `param_3` (`uint`): Acre row coordinate ($r \in [0 \dots 6]$).
- `param_4` (`uint16_t`): 16-bit Acre Model ID (e.g. `0x004E` = `grd_Rw_F_1`, `0x0000` = `grd_F_0`).

## 3. Algorithm & Behavior
1. **Mode Detection:**
   - Calls `Core_GetStateIndex()`. If state is `0xA3` (Tutorial), loads `"Bg/Indoor/Models/idr_room_ChipTutorial.bcres"`.
   - Checks `Core_CheckStateFlag(4, state)`.
     - If flag is 0 (Indoor): formats string `"Bg/Indoor/Models/%s.bcres"`.
     - If flag is non-zero (Outdoor Town Field): formats string `"Bg/Outdoor/Models/%s.bcres"`.
2. **Model Name Resolution:**
   - Calls `Town_GetAcreModelNameById(param_4)` (0x00604628), fetching the model name string from the table at `0x0094D4C4`.
3. **Runtime Acre Grid Addressing:**
   - Applies strict bounds check: `param_3 < 7` (rows) and `param_2 < 7` (cols).
   - Stride formula:
     $$\text{AcrePtr} = \text{param\_1} + 8 + (\text{row} \times 0x738) + (\text{col} \times 0x108)$$
     - Stride per acre struct: `0x108` = **264 bytes**.
     - Stride per acre row: `0x738` = **1848 bytes** ($7 \times 264$).
4. **Model Registration:**
   - Dispatches resource registration via `FUN_00317708(AcrePtr, &local_28, uVar2, 0x80)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_BgModelMgr_LoadAcreModelBcres(int param_1,uint param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined *local_98;
  undefined1 *local_94;
  undefined4 uStack_90;
  undefined1 local_8c [63];
  undefined1 uStack_4d;
  undefined1 auStack_48 [32];
  undefined *local_28;
  undefined1 *local_24;
  
  local_94 = local_8c;
  uStack_90 = 0x40;
  uStack_4d = 0;
  local_8c[0] = 0;
  local_98 = &DAT_009037d0;
  iVar1 = Core_GetStateIndex();
  if (iVar1 == 0xa3) {
    uVar2 = FUN_0054969c(auStack_48,&local_98);
    FUN_00544044(uVar2,"Bg/Indoor/Models/idr_room_ChipTutorial.bcres");
    FUN_00543f70();
  }
  else {
    uVar2 = Core_GetStateIndex();
    iVar1 = Core_CheckStateFlag(4,uVar2);
    if (iVar1 == 0) {
      uVar2 = FUN_0054969c(auStack_48,&local_98);
      uVar2 = FUN_00544044(uVar2,"Bg/Indoor/Models/%s.bcres");
      uVar3 = Town_GetAcreModelNameById(param_4);
      FUN_00544044(uVar2,uVar3);
      FUN_00543f70();
    }
    else {
      uVar2 = FUN_0054969c(auStack_48,&local_98);
      uVar2 = FUN_00544044(uVar2,"Bg/Outdoor/Models/%s.bcres");
      uVar3 = Town_GetAcreModelNameById(param_4);
      FUN_00544044(uVar2,uVar3);
      FUN_00543f70();
    }
  }
  uVar2 = *(undefined4 *)(param_1 + 4);
  (**(code **)(local_98 + 8))(&local_98);
  local_24 = local_94;
  param_1 = param_1 + 8;
  local_28 = &DAT_00903678;
  if (param_3 < 7) {
    param_1 = param_1 + param_3 * 0x738;
  }
  if (param_2 < 7) {
    param_1 = param_1 + param_2 * 0x108;
  }
  FUN_00317708(param_1,&local_28,uVar2,0x80);
  return;
}
```
