# `Player_Inventory_WriteSlotDirect` (0x003221F8)

## 1. Overview
- **Subsystem:** Player / Inventory
- **Role:** Directly writes a 4-byte item descriptor into a specified pocket slot (0..15) and sets the corresponding status byte in the flags array at `+0x40`.
- **Address:** `0x003221F8`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to player inventory structure.
- `param_2` (`uint`): Slot index (`param_2 < 0x10`).
- `param_3` (`undefined4`): Item descriptor to write.
- `param_4` (`undefined4`): Desired status flag.
- `param_5` (`int`): Optional destination buffer to copy previous slot contents.
- **Return Value:** `1` if slot index is valid (`< 16`), `0` if out of bounds.

## 3. Data Layout & Byte Offsets
- **Pockets Slot Array (`param_1 + param_2 * 4`):**
  - Stride: 4 bytes per item (`0x00`..`0x3F` for slots 0..15).
  - Item written via `FUN_002fc978(param_1 + param_2 * 4, &uStack_20)`.
- **Status Byte Array (`param_1 + param_2 + 0x40`):**
  - Stride: 1 byte per slot (`0x40`..`0x4F` for slots 0..15).
  - Value `2`: Wrapped gift present (detected via `FUN_0053526c`).
  - Value `0`: Standard unwrapped inventory item.
- **T&T Catalog Registration:**
  - If item is new and player is active, registers item ID into catalog via `FUN_006b63c8`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Player_Inventory_WriteSlotDirect(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uStack_20;
  
  if (param_2 < 0x10) {
    uStack_20 = param_4;
    FUN_002fc9c4(&uStack_20,param_3);
    iVar3 = FUN_002fe5cc(&uStack_20);
    if (iVar3 != 0) {
      if (((DAT_00aae14c != 0) && (DAT_00aae14c + 0x6bd0 == param_1)) &&
         (iVar3 = FUN_0076b68c(&uStack_20), iVar3 != 0)) {
        uVar2 = FUN_003056bc(&uStack_20);
        uVar4 = FUN_002fd0f8();
        FUN_006b63c8(uVar4,uVar2);
      }
      FUN_006b895c(&uStack_20);
    }
    iVar3 = FUN_006b9160(&uStack_20);
    if (iVar3 == 0) {
      return 0;
    }
    iVar3 = FUN_0053526c(&uStack_20);
    if ((iVar3 == 0) || (-1 < *(char *)(iVar3 + 2))) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    FUN_002fc978(param_1 + param_2 * 4,&uStack_20);
    if (bVar1) {
      *(undefined1 *)(param_1 + param_2 + 0x40) = 2;
    }
    else {
      *(char *)(param_1 + param_2 + 0x40) = (char)param_4;
    }
    if (param_5 != 0) {
      FUN_002fc978(param_5,&uStack_20);
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
```
