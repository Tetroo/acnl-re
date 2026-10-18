# `Item_BsHandItem_ctor` (0x0018FC08)

## 1. Overview
- **Subsystem:** Item / Actor Factory ECS
- **Role:** Primary constructor for actor class 622 (`BsHandItem`). Instantiates and initializes the active equipped hand tool actor (shovel, bug net, fishing rod, watering can, slingshot, axe), attaches the vtable, and initializes internal tool subcomponents.
- **Address:** `0x0018FC08`
- **Status:** `done`

## 2. Arguments & Return Value
- `void` (factory constructor invoked via actor dispatcher `0x0051FD74`).
- **Return Value:** Pointer to the initialized `BsHandItem` actor instance.

## 3. Data Layout & Construction Chain
- **Actor ID:** 622 (`0x26E`) in master registry table `0x00952FB0`.
- **Inheritance & Vtable:**
  - Base class: `AcObjectBase` initialized via `FUN_00520ae4()` (allocates runtime handle `0x0074695C`, clears base fields `+0x00`..`+0x13`).
  - Vtable assignment: `*puVar1 = &PTR_Core_BsHandItem_Dtor_008e9b84` (`0x008E9B84`).
- **Subcomponent Initialization:**
  - Calls `FUN_00301d9c(puVar1 + 5, FUN_001cb3e8, 0x78, 4)`:
    - Offset `+0x14` (`puVar1 + 5` words): Pointer to tool state structure.
    - `0x78` (120 bytes): Internal tool state descriptor size.
    - Initializer callback: `FUN_001cb3e8`.
- **Return Adjustment:**
  - `iVar2` is returned from `FUN_00301d9c` pointing to the subcomponent at `+0x14`.
  - The function returns `iVar2 - 0x14`, restoring the original base pointer to `puVar1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Item_BsHandItem_ctor(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)FUN_00520ae4();
  *puVar1 = &PTR_Core_BsHandItem_Dtor_008e9b84;
  iVar2 = FUN_00301d9c(puVar1 + 5,FUN_001cb3e8,0x78,4);
  return iVar2 + -0x14;
}
```
