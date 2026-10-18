# `Weather_BsThunderMgr_TickLightning` (0x001FE8DC)

## 1. Overview
- **Subsystem:** Weather / Thunder & Lightning
- **Role:** Per-frame lightning tick for `BsThunderMgr`. Checks minute strike schedule, triggers full-screen flash, and dispatches directional indoor/outdoor thunder sound effects.
- **Address:** `0x001FE8DC`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsThunderMgr` instance (100 bytes / `0x64`).
- **Return Value:** `2` (Continue active state).

## 3. Algorithm & Behavior
1. **Hour Transition Check:**
   - Queries current hour and minute from primary time singleton via `GetTimeSingletonPrimary()`.
   - Compares cached hour (`+0x57`) and minute (`+0x58`).
   - If hour changed, regenerates 60-byte schedule via [`Weather_BsThunderMgr_GenerateMinuteStrikes`](../functions/001FE740_Weather_BsThunderMgr_GenerateMinuteStrikes.md) (`0x001FE740`).
2. **Manual Force-Strike Trigger:**
   - Checks byte `+0x60`. If non-zero, sets `minute_strike_map[current_minute] = 1` and resets `+0x60 = 0`.
3. **Lightning Strike Dispatch:**
   - Evaluates `minute_strike_map[current_minute]` (offset `param_1 + current_minute + 0x13`).
   - If non-zero:
     - Clears the strike flag (`= 0`).
     - Triggers screen color flash overlay: `Weather_TriggerScreenFlash(1, 0, 10, 100)` (`0x001E6304`).
     - Checks if audio engine is active (`FUN_00582c40() != 0`).
     - Checks indoor state flag (`Core_CheckStateFlag(4, Core_GetStateIndex())`):
       - Outdoors: plays thunder strike SFX `0x01000780`.
       - Indoors: plays muffled thunder rumble SFX `0x0100077F`.
     - Dispatches audio playback via `FUN_0058c40c(0, sfx_id)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Weather_BsThunderMgr_TickLightning(int param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = FUN_0012cb48();
  if (iVar2 == 0) {
    iVar2 = GetTimeSingletonPrimary();
    if ((*(char *)(param_1 + 0x57) != *(char *)(iVar2 + 7)) ||
       (iVar2 = GetTimeSingletonPrimary(), *(char *)(param_1 + 0x58) != *(char *)(iVar2 + 8))) {
      Weather_BsThunderMgr_GenerateMinuteStrikes(param_1);
    }
    iVar2 = GetTimeSingletonPrimary();
    cVar1 = *(char *)(iVar2 + 9);
    if (*(char *)(param_1 + 0x60) != '\0') {
      *(undefined1 *)(param_1 + cVar1 + 0x13) = 1;
      *(undefined1 *)(param_1 + 0x60) = 0;
    }
    param_1 = cVar1 + param_1;
    if (*(char *)(param_1 + 0x13) != '\0') {
      *(undefined1 *)(param_1 + 0x13) = 0;
      Weather_TriggerScreenFlash(1,0,10,100);
      iVar2 = FUN_00582c40();
      if (iVar2 != 0) {
        uVar3 = Core_GetStateIndex();
        iVar2 = Core_CheckStateFlag(4,uVar3);
        if (iVar2 == 0) {
          uVar3 = 0x1000780;
        }
        else {
          uVar3 = 0x100077f;
        }
        FUN_0058c40c(0,uVar3);
      }
    }
  }
  return 2;
}
```
