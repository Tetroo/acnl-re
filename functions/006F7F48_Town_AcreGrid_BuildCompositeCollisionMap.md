# `Town_AcreGrid_BuildCompositeCollisionMap` (0x006F7F48)

## 1. Overview
- **Subsystem:** Town / Terrain Collision
- **Role:** Iterates all acres in the active field (`param_1`), bounds-checks 16-bit Acre IDs (`uVar1 < 0x169`), resolves each acre's 3D model name, loads the model's collision block, and computes the composite $128 \times 128$ tile traversability map.
- **Address:** `0x006F7F48`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Active town field manager containing the acre layout grid.
- `param_2` (`int`): Resource package handle / archive dictionary.

## 3. Algorithm & Key Evidence
1. **Grid Dimensions:**
   - `uStack_3c = 0x80; uStack_38 = 0x80;` ($128 \times 128$ tile composite grid).
2. **Acre Model Bounds Check:**
   - Extracts 16-bit Acre ID from grid cell: `uVar1 = *puVar4`.
   - `uVar1 < 0x169`: Exactly **361** master acre models in ACNL (`0x169 = 361`).
3. **Model Name Resolution:**
   - Calls `Town_GetAcreModelNameById(uVar1)` (`0x00604628`), returning strings like `"grd_F_0"`, `"grd_Ms_3"`, `"grd_Rw_F_1"`.
4. **Archive Dictionary Lookup:**
   - Calls `uVar7 = FUN_002faa60(iVar5)` (hash calculation).
   - Calls `FUN_00735a34(&local_90, iVar5, uVar7)`: searches Patricia tree dictionary of the model package for the acre model.
   - Computes offset to collision payload: `iVar11 = *(int *)(iVar5 + 0xc)`.
5. **Tile Iteration & Traversability Compositing:**
   - Computes base world tile coordinates: `FUN_006a5ed8(&local_68, &local_64, local_80, local_7c)`.
   - Iterates tiles `(local_70, local_6c)` within acre ($16 \times 16$).
   - Calls `Town_GetTileRawCollisionByte(iVar3, local_70, local_6c)` (`0x0075C620`).
   - Merges collision flags via `FUN_005cd028` and writes back to composite map via:
     `FUN_006a1c74(&local_40, local_68 + local_70, local_6c + local_64, uVar8 & 0xff)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 **** Town_AcreGrid_BuildCompositeCollisionMap(int param_1,int param_2)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  ushort *puVar4;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int local_90;
  undefined4 local_8c;
  undefined1 auStack_88 [8];
  undefined4 local_80;
  undefined4 local_7c;
  undefined1 auStack_78 [8];
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined4 ***local_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 auStack_34 [16];
  
  if (param_1 == 0) {
    return (undefined4 ****)0x0;
  }
  local_40 = *(undefined4 ****)(param_1 + 0x28);
  if ((undefined4 ****)local_40 != (undefined4 ****)0x0 && param_2 != 0) {
    uStack_3c = 0x80;
    uStack_38 = 0x80;
    FUN_00747264(auStack_60,param_1);
    uVar2 = FUN_0057abf0();
    FUN_00747264(auStack_50,uVar2);
    FUN_0074729c(auStack_88,param_1);
    iVar3 = FUN_00747204(auStack_88,auStack_60);
    if (iVar3 != 0) {
      do {
        puVar4 = (ushort *)FUN_00317184(param_1,local_80,local_7c);
        if (puVar4 != (ushort *)0x0) {
          uVar1 = *puVar4;
          iVar3 = FUN_00751934(param_1,local_80,local_7c);
          if ((uVar1 < 0x169) && (iVar3 != 0)) {
            iVar5 = Town_GetAcreModelNameById(uVar1);
            piVar6 = (int *)(*(int *)(param_2 + 8) + 0x28);
            iVar10 = *piVar6;
            local_90 = 0;
            if (iVar10 != 0) {
              local_90 = (int)piVar6 + iVar10;
            }
            if (local_90 == 0 || iVar5 == 0) {
LAB_006f80b4:
              iVar10 = 0;
            }
            else {
              uVar7 = FUN_002faa60(iVar5);
              iVar5 = FUN_00735a34(&local_90,iVar5,uVar7);
              if (iVar5 == 0) goto LAB_006f80b4;
              iVar11 = *(int *)(iVar5 + 0xc);
              iVar10 = 0;
              if (iVar11 != 0) {
                iVar10 = iVar11 + iVar5 + 0xc;
              }
            }
            if (iVar10 != 0) {
              local_68 = 0;
              local_64 = 0;
              local_90 = 0;
              local_8c = 0;
              FUN_006a5ed8(&local_68,&local_64,local_80,local_7c);
              FUN_006a1c90(auStack_34,iVar10);
              FUN_0074729c(auStack_78,uVar2);
              iVar5 = FUN_00747204(auStack_78,auStack_50);
              while (iVar5 != 0) {
                uVar7 = Town_GetTileRawCollisionByte(iVar3,local_70,local_6c);
                uVar8 = FUN_00317f50(auStack_34,local_70,local_6c);
                uVar9 = FUN_005cd028(uVar7);
                if ((int)uVar8 < 0) {
                  uVar8 = 0;
                }
                else if ((int)uVar9 < (int)uVar8) {
                  uVar8 = uVar9;
                }
                FUN_006a1c74(&local_40,local_68 + local_70,local_6c + local_64,uVar8 & 0xff);
                FUN_0052e19c(auStack_78);
                iVar5 = FUN_00747204(auStack_78,auStack_50);
              }
            }
          }
        }
        FUN_0052e19c(auStack_88);
        iVar3 = FUN_00747204(auStack_88,auStack_60);
      } while (iVar3 != 0);
    }
    local_40 = &local_40;
  }
  return (undefined4 ****)local_40;
}
```
