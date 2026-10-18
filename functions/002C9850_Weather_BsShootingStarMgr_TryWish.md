# `Weather_BsShootingStarMgr_TryWish` (0x002C9850)

## 1. Overview
- **Subsystem:** Weather / Shooting Stars
- **Role:** Handles player wishing on an active shooting star (triggered when player presses A while tilted up and empty-handed). Spawns sparkle burst particle effects (`0x194`, `0x195`) and triggers confirmation chime SFX (`0x01000571`).
- **Address:** `0x002C9850`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int`): Pointer to `BsShootingStarMgr` instance (`DAT_0094F614`).
- **Return Value:**
  - `1`: Successfully registered wish on visible star.
  - `0`: No active star visible or star already wished upon.

## 3. Algorithm & Behavior
1. **Pre-flight Check:**
   - Scans 4 shooting star slots (`iVar2 = 0..3`).
   - Verifies if any slot has remaining lifetime frames (`slot_timer > 0`) and active primary particle emitter (`FUN_0071f7f0(...) != 0`).
   - If no valid star is currently visible in the sky, immediately returns `0`.
2. **Wish Confirmation & Particle Triggers:**
   - For the first valid star:
     - Verifies secondary sparkle emitter (`+0xD4`) is not already active (prevents double-wishing on the same star).
     - Activates sparkle particle emitter `0x194` at `param_1 + iVar2 * 0x18 + 0xD4` via `FUN_00207768`.
     - Activates burst particle emitter `0x195` at `+0x134`.
     - Plays success chime sound effect `0x01000571` on the star's 3D positional audio channel (`param_1 + iVar2 * 0x60 + 0x224`).
     - Updates emitter orientation matrices via [`Weather_BsShootingStarMgr_UpdateStarMatrix`](0x002C965C).
     - Returns `1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Weather_BsShootingStarMgr_TryWish(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_48 [52];
  
  iVar2 = 0;
  while ((*(int *)(param_1 + iVar2 * 4 + 0x210) < 1 &&
         (iVar1 = FUN_0071f7f0(param_1 + iVar2 * 0x18 + 0x14), iVar1 == 0))) {
    iVar2 = iVar2 + 1;
    if (3 < iVar2) {
      return 0;
    }
  }
  iVar2 = 0;
  do {
    if (0 < *(int *)(param_1 + iVar2 * 4 + 0x210)) {
      iVar3 = param_1 + iVar2 * 0x18;
      iVar1 = FUN_0071f7f0(iVar3 + 0x14);
      if ((iVar1 != 0) && (iVar1 = FUN_0071f7f0(iVar3 + 0xd4), iVar1 == 0)) {
        iVar1 = FUN_00207768(param_1 + iVar2 * 0x18 + 0xd4,0x194,auStack_48,2);
        if (iVar1 != 0) {
          FUN_00207768(iVar3 + 0x134,0x195,auStack_48,2);
          FUN_002504d8(param_1 + iVar2 * 0x60 + 0x224,0x1000571);
        }
        Weather_BsShootingStarMgr_UpdateStarMatrix(param_1,iVar2);
        return 1;
      }
    }
    iVar2 = iVar2 + 1;
    if (3 < iVar2) {
      return 0;
    }
  } while( true );
}
```
