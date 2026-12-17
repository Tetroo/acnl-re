# Item_LoadModelByItemId (`0x005360B0`)

## Overview
Maps a 16-bit Animal Crossing Item ID to its corresponding 3D BCRES model file located in RomFS `Item/Model/%s.bcres`.
Handles item ID sanitization via `Item_GetIndexFromItemId` (`0x00767DB8`), queries the master static model name pointer table `DAT_00870950` (5,931 entries), formats the string, and delegates to the resource loader `FUN_004ED5B4`.

---

## Metadata
- **Address:** `0x005360B0`
- **Subsystem:** `Item`
- **Status:** `done`
- **Build Target:** `0004000000198F00` (Welcome amiibo EUR Multi5)
- **ELF Offset:** `0x004460B0`

---

## Decompiled Implementation (Ghidra 12.1.3 Literal)

```c
uint Item_LoadModelByItemId(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined8 param_5,undefined4 param_6,undefined4 param_7)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined *local_84;
  undefined1 *local_80;
  undefined4 uStack_7c;
  undefined1 local_78 [63];
  undefined1 uStack_39;
  undefined4 local_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  
  iVar1 = FUN_00769bec(param_2);
  if (iVar1 != 0) {
    local_38 = (undefined4)param_5;
    uStack_34 = (undefined4)((ulonglong)param_5 >> 0x20);
    uStack_30 = param_6;
    uVar2 = FUN_005352b4(param_1,param_2,param_3,param_4);
    return uVar2;
  }
  uVar2 = Item_GetIndexFromItemId(param_2);
  if (((-1 < (int)uVar2) && (uVar2 < 0x172b)) &&
     (iVar1 = *(int *)(&DAT_00870950 + uVar2 * 4), iVar1 != 0)) {
    local_80 = local_78;
    uStack_7c = 0x40;
    uStack_39 = 0;
    local_78[0] = 0;
    local_84 = &DAT_009037d0;
    uVar3 = FUN_0054969c(&local_38,&local_84);
    uVar3 = FUN_00544044(uVar3,"Item/Model/%s.bcres");
    FUN_00544044(uVar3,iVar1);
    FUN_00543f70();
    FUN_00535df8(param_1,&local_84,param_2,iVar1,param_7);
    iVar1 = FUN_004ed5b4(param_1,&local_84,param_3,0x80);
    if (iVar1 != 0) {
      FUN_00535d54(param_1,param_2);
    }
    return (uint)(iVar1 != 0);
  }
  return 0;
}
```

---

## Technical Details

### 1. Item ID to Index Transformation
Calls `Item_GetIndexFromItemId` (`0x00767DB8`):
```c
int Item_GetIndexFromItemId(ushort *param_1)
{
  if ((*param_1 & 0xffff7fff) - 0x2000 < 0x172b) {
    return (*param_1 & 0xffff7fff) - 0x2000;
  }
  return -1;
}
```
- Item ID base: `0x2000` (all game items start from this offset).
- Bit 15 (`0x8000`) is masked out (flags wrapping / present state).
- Total indexed item range: `0x172B` = 5,931 items.

### 2. Model Lookup Table (`DAT_00870950`)
Array of 5,931 pointers (`const char*`) to ASCII model names.
- Seashells (`0x208C`..`0x2095` $\implies$ indices 140..149):
  - `0x208C`: `"int_shl_akoya"`
  - `0x208D`: `"int_shl_hora"`
  - `0x208E`: `"int_shl_syako"`
  - `0x208F`: `"int_shl_sango"`
  - `0x2090`: `"int_shl_hone"`
  - `0x2091`: `"int_shl_hotate"`
  - `0x2092`: `"int_shl_ebisu"`
  - `0x2093`: `"int_shl_takara"`
  - `0x2094`: `"int_shl_sanddollar"`
  - `0x2095`: `"int_shl_kaki"`
- Fruits (`0x2018`..`0x2029` $\implies$ indices 24..41):
  - `0x2018`: `"int_fru_apple"`
  - `0x2019`: `"int_fru_orange"`
  - `0x201A`: `"int_fru_pear"`
  - `0x201B`: `"int_fru_peach"`
  - `0x201C`: `"int_fru_cherry"`
  - `0x2025`: `"int_fru_apple_d"` (Perfect apple)
  - etc.

### 3. RomFS Resource Loading
Constructs path `"Item/Model/%s.bcres"` and loads the CGFX/BCRES package into memory via `FUN_004ED5B4`.
