# `Save_CalculateCrc32_SaveBuffer` (0x00319340)

## 1. Overview
- **Subsystem:** Save / Integrity Verification
- **Role:** Core hardware-optimized IEEE 802.3 CRC32 checksum calculator used across the entire save system (`garden_plus.dat`, town acres, player profiles, ABD bank accounts, and exhibition rooms).
- **Address:** `0x00319340`
- **Status:** `done`

## 2. Arguments
- `param_1` (`const byte*`): Pointer to buffer to hash.
- `param_2` (`uint32_t`): Number of bytes to process.
- `param_3` (`uint32_t`): Initial CRC seed (standard `0xFFFFFFFF`).
- `param_4` (`uint32_t`): Final XOR mask (standard `0xFFFFFFFF`).
- **Return Value:** `uint32_t`: Computed 32-bit CRC32 checksum.

## 3. Algorithm & Bitwise Ground Truth
1. Pre-loads first byte:
   $$\text{crc} = \text{Table}[(*\text{param\_1} \oplus \text{param\_3}) \ \& \ \text{0xFF}] \oplus (\text{param\_3} \gg 8)$$
2. Unrolled 2-byte loop:
   For chunks up to `param_2 - 2`:
   - Processes even byte: $\text{crc} = \text{Table}[(b_1 \oplus \text{crc}) \ \& \ \text{0xFF}] \oplus (\text{crc} \gg 8)$
   - Processes odd byte: $\text{crc} = \text{Table}[(b_2 \oplus \text{crc}) \ \& \ \text{0xFF}] \oplus (\text{crc} \gg 8)$
3. Trailing byte:
   Integrates final byte `param_1[param_2 - 1]`.
4. Output XOR:
   Returns $\text{crc} \oplus \text{param\_4}$.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
uint Save_CalculateCrc32_SaveBuffer(byte *param_1,uint param_2,uint param_3,uint param_4)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  int iVar5;
  
  uVar3 = 1;
  uVar2 = *(uint *)(&DAT_008ad4b0 + ((*param_1 ^ param_3) & 0xff) * 4) ^ param_3 >> 8;
  if (param_2 < 0x80000000) {
    if (0 < (int)(param_2 - 2)) {
      pbVar4 = param_1;
      if ((param_2 & 1) != 0) {
        pbVar4 = param_1 + 1;
        uVar2 = *(uint *)(&DAT_008ad4b0 + ((param_1[1] ^ uVar2) & 0xff) * 4) ^ uVar2 >> 8;
      }
      bVar1 = pbVar4[1];
      for (iVar5 = (int)(param_2 - 2) >> 1; iVar5 != 0; iVar5 = iVar5 + -1) {
        uVar3 = (uint)bVar1;
        bVar1 = pbVar4[3];
        uVar2 = *(uint *)(&DAT_008ad4b0 + ((uVar3 ^ uVar2) & 0xff) * 4) ^ uVar2 >> 8;
        uVar2 = *(uint *)(&DAT_008ad4b0 + ((pbVar4[2] ^ uVar2) & 0xff) * 4) ^ uVar2 >> 8;
        pbVar4 = pbVar4 + 2;
      }
    }
    if (-1 < (int)(param_2 - 2)) {
      uVar2 = *(uint *)(&DAT_008ad4b0 + ((param_1[param_2 - 1] ^ uVar2) & 0xff) * 4) ^ uVar2 >> 8;
    }
  }
  else {
    do {
      pbVar4 = param_1 + uVar3;
      uVar3 = uVar3 + 1;
      uVar2 = *(uint *)(&DAT_008ad4b0 + ((*pbVar4 ^ uVar2) & 0xff) * 4) ^ uVar2 >> 8;
    } while (uVar3 != param_2);
  }
  return uVar2 ^ param_4;
}
```
