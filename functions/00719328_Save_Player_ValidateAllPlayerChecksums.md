# `Save_Player_ValidateAllPlayerChecksums` (0x00719328)

## 1. Overview
- **Subsystem:** Save / Player Profile Verification
- **Role:** Iterates across all 4 player slots in `garden_plus.dat`, validating dual independent CRC32 checksums for each player block (stride `0xA480` = 42,112 bytes).
- **Address:** `0x00719328`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to players array within savefile buffer.
- `param_2` (`undefined4`): Context reference parameter.
- **Return Value:** `uint32_t`: `1` if all 4 player slots pass both CRC32 integrity checks, `0` if any player slot is corrupted.

## 3. Algorithm & Player Savefile Binary Layout
Each player slot occupies strictly `42,112` bytes (`0xA480`) and contains **two independent CRC32 checksums**:

### Section 1: Player Profile (27,528 bytes)
- Offset `+0x0000`: 32-bit CRC32 checksum covering the following `0x6B84` bytes.
- Offset `+0x0004`: Player name, gender, facial appearance, hair, badges, encyclopedia, pockets (16 items), wallet, and design patterns.
- Verified via `Save_Player_ValidateProfileCrc32(player_ptr)`.

### Section 2: Extended Data & ABD (14,584 bytes)
- Offset `+0x6B88`: 32-bit CRC32 checksum covering the following `0x38F4` bytes.
- Offset `+0x6B8C`: Obfuscated ABD bank savings account (`8` bytes), letters and mail storage, custom patterns, and amiibo statistics.
- Verified via:
  $$\text{crc}_2 = \text{Save\_CalculateCrc32\_SaveBuffer}(iVar5 + \text{0x6B8C}, \text{0x38F4}, \text{0xFFFFFFFF})$$
  $$\text{Match} \iff *(int*)(iVar5 + \text{0x6B88}) == \text{crc}_2$$

Total slot size:
$$4 + \text{0x6B84} + 4 + \text{0x38F4} = 4 + 27524 + 4 + 14580 = 42112 \text{ bytes } (\text{0xA480})$$

All 4 player results are combined via bitwise AND:
$$\text{result} = \text{slot}_0 \ \& \ \text{slot}_1 \ \& \ \text{slot}_2 \ \& \ \text{slot}_3$$

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
uint Save_Player_ValidateAllPlayerChecksums(int param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 1;
  uVar3 = 0;
  do {
    iVar5 = param_1 + uVar3 * 0xa480;
    iVar1 = Save_Player_ValidateProfileCrc32(iVar5,uVar3,param_2);
    if ((iVar1 == 0) ||
       (iVar1 = Save_CalculateCrc32_SaveBuffer(iVar5 + 0x6b8c,0x38f4,0xffffffff),
       *(int *)(iVar5 + 0x6b88) != iVar1)) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
    uVar3 = uVar3 + 1;
    uVar4 = uVar4 & uVar2;
  } while (uVar3 < 4);
  return uVar4;
}
```
