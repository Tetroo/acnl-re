# `Player_Abd_SetBalance` (0x003035C4)

## 1. Overview
- **Subsystem:** Save / Player ABD Bank Account
- **Role:** Encrypts and obfuscates the player's Automatic Bell Dispenser (ABD) savings bank account balance into the 8-byte structure at player offset `+0x6B8C`. Generates a random 16-bit key, random bit rotation shift, and computes the 8-bit checksum byte with constant `0xBA`.
- **Address:** `0x003035C4`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to 8-byte `AbdAccount` structure (`+0x6B8C`).
- `param_2` (`int`): New Bell balance to store (0 to 999,999,999 Bells).
- **Return Value:** `void`.

## 3. Algorithm & 8-Byte Obfuscation Process
1. Key Generation:
   Generates random 16-bit key: `key = FUN_002ff788(0x10000)` (0..65535).
   Stores into `*(ushort*)(param_1 + 4)`.
2. Shift Generation:
   Generates random rotation shift: `shift = FUN_002ff788(0x1A)` (0..25).
   Stores into `*(byte*)(param_1 + 6)`.
3. Additive Obfuscation & Bit Rotation:
   $$\text{unrotated} = \text{key} + \text{0x8F187432} + \text{balance}$$
   Rotates bits left by `shift + 4` positions:
   $$\text{payload} = \text{ROL32}(\text{unrotated}, \text{shift} + 4)$$
   Stores into `*(uint32_t*)param_1`.
4. Checksum Calculation:
   $$\text{checksum} = (\text{payload}_0 + \text{payload}_1 + \text{payload}_2 + \text{payload}_3 + \text{0xBA}) \ \& \ \text{0xFF}$$
   (In code implemented as addition with `-0x46`, identical to `+ 0xBA` modulo 256).
   Stores into `*(byte*)(param_1 + 7)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Player_Abd_SetBalance(int *param_1,int param_2)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  undefined8 uVar4;
  
  uVar2 = FUN_002ff788(0x10000);
  *(undefined2 *)(param_1 + 1) = uVar2;
  bVar1 = FUN_002ff788(0x1a);
  *(byte *)((int)param_1 + 6) = bVar1;
  uVar4 = FUN_002faac0(*(ushort *)(param_1 + 1) + 0x8f187432 + param_2,0,bVar1 + 4);
  iVar3 = (int)uVar4 + (int)((ulonglong)uVar4 >> 0x20);
  *param_1 = iVar3;
  *(char *)((int)param_1 + 7) =
       (char)iVar3 + (char)((uint)iVar3 >> 0x18) +
       (char)((uint)iVar3 >> 0x10) + (char)((uint)iVar3 >> 8) + -0x46;
  return;
}
```
