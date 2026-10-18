# `Mail_CreateSpecialLetter` (0x005CB34C)

## 1. Overview
- **Subsystem:** Save / Mail & Letter System
- **Role:** Generates an official special system letter (such as post office monthly interest notices `"Mail_SP_Postoffice"`, ABD milestone gifts, Nintendo DLC greetings, or villager move-in cards) with item attachments.
- **Address:** `0x005CB34C`
- **Status:** `done`

## 2. Arguments
- `param_1`: Template identifier tag.
- `param_2`: Recipient player ID.
- `param_3`: Recipient player town ID.
- `param_4`: Recipient name string.
- `param_5`: Attached item ID descriptor (64-bit).
- `param_6`: Stationery stationery index.
- **Return Value:** `undefined4`: 32-bit handle / status of the dispatched letter.

## 3. Algorithm
1. Initializes stack scratch buffer (312 bytes) via `Core_ConstructObject_0022E0B4`.
2. Binds vtable callback `local_28 = &DAT_0088d734`.
3. Populates letter fields via template parser `FUN_0022daf4`.
4. Attaches item gift and encodes letter content.
5. Dispatches into player mail delivery queue via `FUN_00303ba0`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4
Mail_CreateSpecialLetter
          (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
          undefined8 param_5,undefined4 param_6)

{
  undefined4 uVar1;
  undefined1 auStack_160 [312];
  undefined4 *local_28;
  undefined4 uStack_24;
  
  local_28 = &DAT_0088d734;
  uStack_24 = param_6;
  Core_ConstructObject_0022E0B4(auStack_160);
  FUN_0022e084(auStack_160);
  uVar1 = FUN_0022e098(auStack_160);
  (*(code *)*local_28)(&local_28,uVar1);
  FUN_0022daf4(auStack_160,param_1,param_2,param_3,param_4,(int)param_5,
               (int)((ulonglong)param_5 >> 0x20));
  FUN_0022e070(auStack_160);
  uVar1 = FUN_00303ba0(auStack_160);
  Core_ConstructObject_0022E164(auStack_160);
  return uVar1;
}
```
