# `Save_InitSingleVillagerRecord` (0x00308D08)

## 1. Overview
- **Subsystem:** Save / Villager Management
- **Role:** Initializes a single 9,496-byte (`0x2518`) town villager record in `garden_plus.dat`, constructing 4 resident letters (`0x280` = 640 bytes each) at offset `+0x1810`, 1 letter buffer at offset `+0x2210`, and setting default moving-in date year to 2011 (`0x7DB`).
- **Address:** `0x00308D08`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base address of a single 9,496-byte villager record.
- **Return Value:** `void`.

## 3. Algorithm & Internal Structure Offsets
Inside the `0x2518`-byte villager block:
- Offset `+0x0030`: Furniture and interior layout items via `FUN_003059dc`.
- Offset `+0x08A0`: Catchphrase and greeting strings via `FUN_0030581c`.
- Offset `+0x08BE`: Villager tail/clothing rig via `Player_ConstructPlayerTailObject`.
- Offset `+0x08EE`: 16 dialogue memory records (stride `0xF2` = 242 bytes each) via `FUN_003083cc`.
- Offset `+0x1810`: 4 saved mail letters (stride `0x280` = 640 bytes each) initialized via `Save_Mail_ConstructLetter640B`.
- Offset `+0x2210`: 1 active received letter (640 bytes) via `Save_Mail_ConstructLetter640B`.
- Offset `+0x2490`: Default baseline year `0x7DB` (decimal **2011**).
- Offset `+0x2508`: Personality and speech flags set to `7`.
- Offset `+0x2514`..`+0x2516`: Unassigned inventory clothing items set to `0xFF`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Save_InitSingleVillagerRecord(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  FUN_003083a4();
  FUN_003059dc(param_1 + 0x30);
  FUN_0030581c(param_1 + 0x8a0);
  FUN_006bb094(param_1 + 0x8b6);
  Player_ConstructPlayerTailObject(param_1 + 0x8be);
  iVar4 = param_1 + 0x8c6;
  iVar1 = 0;
  do {
    FUN_002fc978(iVar4,&DAT_0095afdc);
    iVar1 = iVar1 + 1;
    iVar4 = iVar4 + 4;
  } while (iVar1 < 4);
  iVar4 = param_1 + 0x8d6;
  iVar1 = 0;
  do {
    FUN_002fc978(iVar4,&DAT_0095afdc);
    iVar1 = iVar1 + 1;
    iVar4 = iVar4 + 4;
  } while (iVar1 < 4);
  FUN_002fc978(param_1 + 0x8e6,&DAT_0095afdc);
  FUN_002fc978(param_1 + 0x8ea,&DAT_0095afdc);
  uVar2 = 0;
  do {
    FUN_003083cc(uVar2 * 0xf2 + param_1 + 0x8ee);
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x10);
  iVar1 = 0;
  do {
    Save_Mail_ConstructLetter640B(iVar1 * 0x280 + param_1 + 0x1810);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  Save_Mail_ConstructLetter640B(param_1 + 0x2210);
  *(undefined2 *)(param_1 + 0x2490) = 0x7db;
  Save_Mail_ConstructLetter640B(param_1 + 0x2210);
  uVar2 = 0;
  do {
    Save_Mail_ConstructLetter640B(uVar2 * 0x280 + param_1 + 0x1810);
    uVar3 = uVar2 + 1;
    *(undefined2 *)((uVar2 & 0xff) * 2 + param_1 + 0x2492) = 0x7db;
    uVar2 = uVar3;
  } while ((int)uVar3 < 4);
  *(undefined1 *)(param_1 + 0x2508) = 7;
  FUN_00300890(param_1 + 0x250a);
  *(undefined1 *)(param_1 + 0x250e) = 2;
  *(undefined1 *)(param_1 + 0x250f) = 0x18;
  *(undefined1 *)(param_1 + 0x2514) = 0xff;
  *(undefined1 *)(param_1 + 0x2515) = 0xff;
  *(undefined1 *)(param_1 + 0x2516) = 0xff;
  *(undefined1 *)(param_1 + 0x2517) = 0;
  *(undefined4 *)(param_1 + 0x2510) = 0;
  return;
}
```
