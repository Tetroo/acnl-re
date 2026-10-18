# `Player_Abd_GetBalance` (0x00303700)

## 1. Overview
- **Subsystem:** Save / Player ABD Bank Account
- **Role:** Decrypts and validates the player's obfuscated Automatic Bell Dispenser (ABD) savings bank account balance from the 8-byte structure at player offset `+0x6B8C`.
- **Address:** `0x00303700`
- **Status:** `done`

## 2. Arguments
- `param_1` (`uint32_t*`): Pointer to 8-byte `AbdAccount` structure (`+0x6B8C`).
- **Return Value:** `int`: Decrypted Bell balance (0 to 999,999,999 Bells), or `0` if checksum validation fails.

## 3. Algorithm & 8-Byte Obfuscation Layout
The 8-byte structure is laid out as:
- Bytes 0..3: Obfuscated 32-bit rotated payload `uVar1`.
- Bytes 4..5: 16-bit additive key `key`.
- Byte 6: 8-bit rotation shift `shift`.
- Byte 7: 8-bit checksum byte.

### Verification Formula:
$$\text{Expected Checksum} = (u_1 + (u_1 \gg 8) + (u_1 \gg 16) + (u_1 \gg 24) + \text{0xBA}) \ \& \ \text{0xFF}$$

### Decryption Formula:
If `Stored Checksum == Expected Checksum`:
$$\text{balance} = \text{ROL32}(u_1, 28 - \text{shift}) - (\text{key} + \text{0x8F187432})$$
Else returns `0`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Player_Abd_GetBalance(uint *param_1)

{
  uint uVar1;
  int iVar2;
  undefined8 uVar3;
  
  uVar1 = *param_1;
  if ((uint)*(byte *)((int)param_1 + 7) ==
      ((uVar1 >> 0x10) + (uVar1 >> 8) + uVar1 + (uVar1 >> 0x18) + 0xba & 0xff)) {
    uVar3 = FUN_002faac0(uVar1,0,0x1c - (uint)*(byte *)((int)param_1 + 6));
    iVar2 = ((int)uVar3 + (int)((ulonglong)uVar3 >> 0x20)) - ((ushort)param_1[1] + 0x8f187432);
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}
```
