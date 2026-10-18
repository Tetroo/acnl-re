# `Save_Thunk_AllocateAndConstructSaveBuffer` (0x00304F70)

## 1. Overview
- **Subsystem:** Save / Memory Allocation
- **Role:** Allocates the master 563,968-byte (`0x89B00`) heap buffer with 128-byte alignment (`0x80`) for `garden_plus.dat`, zeroes the memory, seeds random town parameters via Xorshift128 PRNG, and executes constructors for all town, player, and mail sub-objects.
- **Address:** `0x00304F70`
- **Status:** `done`

## 2. Arguments
- None (operates on global save buffer pointer `DAT_0095af74`).
- **Return Value:** `void`.

## 3. Algorithm & Allocation Layout
1. Allocates master buffer:
   `DAT_0095af74 = allocate(0x89B00, 0x80)` (563,968 bytes, 128-byte aligned).
2. Zeroes buffer memory:
   `FUN_002f8280(DAT_0095af74, 0x89B00)`.
3. Constructs sub-objects:
   - Town layout master constructor: `Save_SaveObjectMasterConstructor(buffer + 0x20)`
   - Small Map state object: `Core_ConstructSmallMapStateObject(buffer + 0x71880)`
   - Letter storage for 4 players: `Save_Player_InitMailPockets(buffer + i * 0x6E2 + 0x1CE56)`
4. Seeds Xorshift128 PRNG:
   Generates initial entropy via `Core_Prng_NextXorShift128(DAT_009743c0)` and stores initial seed values into `buffer[0]` and `buffer[1]`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Save_Thunk_AllocateAndConstructSaveBuffer(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  undefined4 extraout_r1;
  undefined8 uVar4;
  
  if (DAT_0095af74 == (int *)0x0) {
    DAT_0095af74 = (int *)(**(code **)(**(int **)(DAT_0095af7c + 4) + 0x18))
                                    (*(int **)(DAT_0095af7c + 4),0x89b00,0x80);
    FUN_002f8280(DAT_0095af74,0x89b00);
    piVar1 = DAT_0095af74;
    if (DAT_0095af74 != (int *)0x0) {
      FUN_002f8280(DAT_0095af74,0x89b00);
      iVar2 = Save_SaveObjectMasterConstructor(piVar1 + 0x20);
      iVar2 = Core_ConstructSmallMapStateObject(iVar2 + 0x71880);
      iVar2 = FUN_002d3f54(iVar2 + 0x24);
      iVar2 = FUN_002a6b48(iVar2 + 0xbe8);
      iVar2 = FUN_00301d9c(iVar2 + 0x144c,FUN_006f426c,0x1b88,4);
      iVar2 = FUN_00301d9c(iVar2 + 0x6e20,&DAT_006cc084,0x5a0,4);
      uVar4 = FUN_00301d9c(iVar2 + 0x1680,FUN_002ff264,0x280,0x50);
      iVar2 = (int)uVar4;
      FUN_005ccfa0(iVar2 + 0xc800,(int)((ulonglong)uVar4 >> 0x20),0xffffffff,0x7fffffff);
      FUN_005ccfa0(iVar2 + 0xc808,extraout_r1,0xffffffff,0x7fffffff);
      iVar2 = FUN_001deef4(iVar2 + 0xc810);
      iVar2 = FUN_001b19d4(iVar2 + 0x220);
      iVar2 = FUN_001b19d4(iVar2 + 0x290);
      FUN_00279f04(iVar2 + 0x298);
    }
    piVar1 = DAT_0095af74;
    iVar2 = Core_Prng_NextXorShift128(DAT_009743c0);
    uVar3 = Core_Prng_NextXorShift128(DAT_009743c0);
    *piVar1 = (int)((ulonglong)uVar3 * 0xffffffff >> 0x20) + 1;
    piVar1[1] = iVar2;
    piVar1[2] = 0;
    ResetSaveBuffer_AllSubObjects(piVar1 + 0x20,(int)((ulonglong)uVar3 * 0xffffffff));
    FUN_002d3f00(piVar1 + 0x1c649);
    iVar2 = 0;
    do {
      Save_Player_InitMailPockets(piVar1 + iVar2 * 0x6e2 + 0x1ce56);
      FUN_006cbff8(piVar1 + iVar2 * 0x168 + 0x1e9de);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
    FUN_001e4418(piVar1 + 0x1ef7e);
    FUN_002a6604(piVar1 + 0x1c943);
    FUN_00279ea0(piVar1 + 0x22354);
    piVar1[0x226b1] = 0;
    piVar1[0x226ae] = 0;
    piVar1[0x226af] = 0;
    piVar1[0x226b2] = 0;
    piVar1[0x226b3] = 0;
    return;
  }
  return;
}
```
