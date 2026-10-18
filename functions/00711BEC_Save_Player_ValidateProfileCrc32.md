# `Save_Player_ValidateProfileCrc32` (0x00711BEC)

## 1. Overview
- **Subsystem:** Save / Player Profile Verification
- **Role:** Verifies the cryptographic CRC32 integrity checksum of a player's profile data block (27,524 bytes / `0x6B84`), comparing the calculated checksum with the 4-byte header stored at the beginning of the player struct.
- **Address:** `0x00711BEC`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to start of player profile structure.
  - Offset `+0x00`: Stored 32-bit CRC32 checksum (`*param_1`).
  - Offset `+0x04`: Start of player profile data payload (`param_1 + 1`).
- **Return Value:** `bool`: `true` (1) if computed checksum matches stored checksum, `false` (0) if corrupted.

## 3. Algorithm & Profile Block Layout
1. Calls master CRC32 calculator:
   `iVar1 = Save_CalculateCrc32_SaveBuffer(param_1 + 1, 0x6B84, 0xFFFFFFFF, ...)`
   Size `0x6B84` corresponds to exactly 27,524 bytes of player data (name, look, inventory, badges, encyclopedia, designs, patterns).
2. Verifies integrity:
   `return *param_1 == iVar1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
bool Save_Player_ValidateProfileCrc32(int *param_1)

{
  int iVar1;
  
  iVar1 = Save_CalculateCrc32_SaveBuffer(param_1 + 1,0x6b84,0xffffffff);
  return *param_1 == iVar1;
}
```
