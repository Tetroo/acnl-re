# `Save_ReadClockHeaderRecord` (0x0056C344)

## 1. Overview
- **Subsystem:** Save / Time Synchronization
- **Role:** Reads the saved RTC clock calibration record (9 bytes) from town save offset `+0x55A8` and reads daylight savings flags from offset `+0x55BA`, forwarding the calibrated time into the game's clock subsystem.
- **Address:** `0x0056C344`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to clock controller instance.
- `param_2` (`undefined4`): Context reference parameter.
- **Return Value:** `undefined1*`: Stack scratch buffer pointer, or `0` if savefile is unmounted.

## 3. Algorithm & Save Offsets
1. Resolves save data buffer via `FUN_002fb8b4(param_2)`.
2. Reads 9-byte raw date/time record from offset `iVar2 + 0x55A8` via `FUN_005d76d4(auStack_18, buffer + 0x55A8, 9)`.
3. Forwards timestamp to clock listener: `(*(code**)(*param_1 + 0x14))(param_1, auStack_18)`.
4. Inspects daylight savings flag byte at `+0x55BA`:
   - If `(bVar1 & 1) == 0`: standard mode (`1`).
   - If `(bVar1 & 1) != 0`: daylight savings / manual offset mode (`2`).
5. Stores mode byte into clock instance via `(*(code**)(*param_1 + 0x24))(param_1)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 * Save_ReadClockHeaderRecord(int *param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 uVar5;
  undefined1 auStack_18 [12];
  
  iVar2 = FUN_002fb8b4(param_2);
  puVar4 = (undefined1 *)0x0;
  if (iVar2 != 0) {
    bVar1 = *(byte *)(iVar2 + 0x55ba);
    FUN_005d76d4(auStack_18,iVar2 + 0x55a8,9);
    (**(code **)(*param_1 + 0x14))(param_1,auStack_18);
    if ((bVar1 & 1) == 0) {
      uVar5 = 1;
    }
    else {
      uVar5 = 2;
    }
    puVar3 = (undefined1 *)(**(code **)(*param_1 + 0x24))(param_1);
    puVar4 = auStack_18;
    if (puVar3 != (undefined1 *)0x0) {
      *puVar3 = uVar5;
      puVar4 = auStack_18;
    }
  }
  return puVar4;
}
```
