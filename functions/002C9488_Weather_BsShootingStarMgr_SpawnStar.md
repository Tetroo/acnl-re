# `Weather_BsShootingStarMgr_SpawnStar` (0x002C9488)

## 1. Overview
- **Subsystem:** Weather / Shooting Stars
- **Role:** Finds an available slot among the 4 shooting star channels, sets the initial star flight lifetime timer from `DAT_0094F62C`, and marks the slot as active.
- **Address:** `0x002C9488`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsShootingStarMgr` instance (`DAT_0094F614`).
- **Return Value:** `void`

## 3. Algorithm & Behavior
1. **Camera & State Pre-check:**
   - Verifies global camera manager is active (`DAT_0094DDD8 != 0`).
   - Verifies outdoor world state (`Core_CheckStateFlag(4, Core_GetStateIndex())`).
2. **Channel Slot Allocation (`iVar2 = 0..3`):**
   - Iterates through the 4 star slots.
   - For each slot, tests if all 4 particle emitter channels (`+0x14`, `+0x74`, `+0xD4`, `+0x134`) are currently inactive (`0`).
   - On first free slot found:
     - Sets remaining lifetime frames: `*(int*)(param_1 + iVar2 * 4 + 0x210) = DAT_0094F62C`.
     - Sets active flag byte: `*(uint8_t*)(param_1 + iVar2 + 0x220) = 1`.
     - Queries base save buffer pointer via `Save_GetSaveBufferPointer()`.
     - Immediately returns.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Weather_BsShootingStarMgr_SpawnStar(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (DAT_0094ddd8 != 0) {
    uVar1 = Core_GetStateIndex();
    iVar2 = Core_CheckStateFlag(4,uVar1);
    if (iVar2 != 0) {
      iVar2 = 0;
      do {
        iVar4 = param_1 + iVar2 * 0x18;
        iVar3 = FUN_0071f7f0(iVar4 + 0x14);
        if ((((iVar3 == 0) && (iVar3 = FUN_0071f7f0(iVar4 + 0x74), iVar3 == 0)) &&
            (iVar3 = FUN_0071f7f0(iVar4 + 0xd4), iVar3 == 0)) &&
           (iVar3 = FUN_0071f7f0(iVar4 + 0x134), iVar3 == 0)) {
          if (iVar2 < 0) {
            return;
          }
          *(undefined4 *)(param_1 + iVar2 * 4 + 0x210) = DAT_0094f62c;
          *(undefined1 *)(param_1 + iVar2 + 0x220) = 1;
          Save_GetSaveBufferPointer();
          return;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < 4);
    }
  }
  return;
}
```
