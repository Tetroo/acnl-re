# `Save_Player_InitSlotRecord` (0x006BC958)

## 1. Overview
- **Subsystem:** Save / Player Management
- **Role:** Master constructor and field initializer for an entire player save slot (`42,112` bytes / `0xA480`) in `garden_plus.dat`. Zeroes the slot memory, initializes inventory, designs, letters, and initializes all obfuscated ABD bank savings accounts (`+0x6B8C`, `+0x6B94`, `+0x6B9C`, `+0x6BA4`, `+0x6F08`) to zero Bells.
- **Address:** `0x006BC958`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to 42,112-byte player slot buffer.
- `param_2` (`int`): Player slot index (0..3).
- **Return Value:** `void`.

## 3. Algorithm & Player Subsystems Setup
1. Zeroes entire player slot:
   `FUN_002f8280(param_1, 0xA480)` (42,112 bytes).
2. Initializes sub-structures:
   - Profile & Encyclopedia: `FUN_0020c528(param_1)`
   - Designs / Badges: `FUN_006ef060(param_1 + 0x8AC4)`
   - Pockets & Mail: `FUN_002beff4(param_1 + 0x8D1C)`
3. Initializes Obfuscated ABD Bank Accounts to 0 Bells:
   - Primary savings: `Player_Abd_SetBalance(param_1 + 0x6B8C, 0)`
   - Home loan mortgage debt: `Player_Abd_SetBalance(param_1 + 0x6B94, 0)`
   - Island savings: `Player_Abd_SetBalance(param_1 + 0x6B9C, 0)`
   - Secondary savings: `Player_Abd_SetBalance(param_1 + 0x6BA4, 0)`
   - Auxiliary ABD: `Player_Abd_SetBalance(param_1 + 0x6F08, 0)`

## 4. Decompiled Implementation (Ghidra 12.1.3 excerpt)
```c
void Save_Player_InitSlotRecord(int param_1,int param_2)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined1 *puVar6;
  uint uVar7;
  undefined1 *puVar8;
  undefined1 auStack_30 [4];
  int iStack_2c;
  int local_28;
  
  uVar1 = *(undefined2 *)(param_1 + 0x8f2c);
  iStack_2c = param_1;
  local_28 = param_2;
  FUN_002f8280(param_1,0xa480);
  FUN_0020c528(param_1);
  FUN_006ef060(param_1 + 0x8ac4);
  puVar8 = (undefined1 *)(param_1 + 0x6c10);
  for (puVar6 = (undefined1 *)(param_1 + 0x6bd0); puVar6 < (undefined1 *)(param_1 + 0x6c10);
      puVar6 = puVar6 + 4) {
    FUN_002fc978(puVar6,&DAT_0095afdc);
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  Player_Abd_SetBalance(param_1 + 0x6f08,0);
  if ((DAT_00aae14c != 0) &&
     ((undefined1 *)(DAT_00aae14c + 0x6bd0) == (undefined1 *)(param_1 + 0x6bd0))) {
    FUN_005c57b8();
  }
  Player_Abd_SetBalance(param_1 + 0x6b8c,0);
  Player_Abd_SetBalance(param_1 + 0x6b94,0);
  Player_Abd_SetBalance(param_1 + 0x6b9c,0);
  FUN_002beff4(param_1 + 0x8d1c);
  Player_Abd_SetBalance(param_1 + 0x6ba4,0);
  *(undefined4 *)(param_1 + 0x6bb0) = 0;
  // ... (initialization of badges, encyclopedia and pockets)
}
```
