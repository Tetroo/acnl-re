# `Save_InitVillagersBlock` (0x0011253C)

## 1. Overview
- **Subsystem:** Save / Villager Management
- **Role:** Initializes the entire town villager data block in `garden_plus.dat` (142,284 bytes / `0x22BCC`), zeroing the buffer and initializing each resident record (stride `0x2518` = 9,496 bytes).
- **Address:** `0x0011253C`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base address of villagers block in save buffer.
- `param_2`, `param_3`, `param_4`: Context parameters forwarded to initialization helpers.
- **Return Value:** `void`.

## 3. Algorithm & Memory Layout
1. Zeroes entire villager buffer:
   `FUN_002f8280(param_1, 0x22BCC)` (142,284 bytes).
2. Initializes block header at `param_1 + 4` via `FUN_00310950`.
3. Resident slot initialization loop:
   Iterates through resident slots starting at offset `param_1 + 0x1976C` with stride `0x2518` (9,496 bytes):
   Calls `Save_InitSingleVillagerRecord(slot_ptr)` (`0x00308D08`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Save_InitVillagersBlock(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  FUN_002f8280(param_1,0x22bcc,param_3,param_4,param_4);
  FUN_00310950(param_1 + 4);
  iVar2 = 0;
  do {
    iVar1 = 0;
    do {
      Save_InitSingleVillagerRecord(iVar2 * 0x4a30 + param_1 + 0x1976c + iVar1 * 0x2518);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 2);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  return;
}
```
