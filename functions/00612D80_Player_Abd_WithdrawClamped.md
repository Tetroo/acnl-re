# `Player_Abd_WithdrawClamped` (0x00612D80)

## 1. Overview
- **Subsystem:** Player / Bank (ABD)
- **Role:** Withdraws an amount of Bells from the player's obfuscated ABD savings account, validating the `0xBA` checksum, decrypting the balance via ROL32, and clamping to 0 (preventing underflow below zero).
- **Address:** `0x00612D80`
- **Status:** `done`

---

## 2. Arguments
- `param_1` (`uint*`): Pointer to the 8-byte `AbdAccount` structure located at `PlayerSaveData + 0x6B8C`.
- `param_2` (`uint`): Withdrawal amount in Bells requested.
- **Return Value:** `void`.

---

## 3. Algorithm
1. Reads `encBalance = *param_1`.
2. Verifies the checksum byte at `param_1 + 7`:
   $$\text{expected} = \left((u \gg 16) + (u \gg 8) + u + (u \gg 24) + 0xBA\right) \ \& \ 0xFF$$
3. If checksum matches:
   $$\text{rot} = \text{ROL32}(u, 28 - \text{shiftAmount})$$
   $$\text{currentBalance} = \text{rot} - (\text{key} + \text{0x8F187432})$$
   Otherwise, sets `currentBalance = 0`.
4. Clamped balance update:
   - If `param_2 <= currentBalance`:
     Calls `Player_Abd_SetBalance(param_1, currentBalance - param_2)`.
   - If `param_2 > currentBalance` (insufficient funds):
     Calls `Player_Abd_SetBalance(param_1, 0)`.

---

## 4. Decompiled Implementation (Ghidra 12.1.3 — fresh run 2026-10-19)
```c
void Player_Abd_WithdrawClamped(uint *param_1,uint param_2)

{
  uint uVar1;
  undefined8 uVar2;
  
  uVar1 = *param_1;
  if ((uint)*(byte *)((int)param_1 + 7) ==
      ((uVar1 >> 0x10) + (uVar1 >> 8) + uVar1 + (uVar1 >> 0x18) + 0xba & 0xff)) {
    uVar2 = Core_Bitwise_ShiftLeft64(uVar1,0,0x1c - (uint)*(byte *)((int)param_1 + 6));
    uVar1 = ((int)uVar2 + (int)((ulonglong)uVar2 >> 0x20)) - ((ushort)param_1[1] + 0x8f187432);
  }
  else {
    uVar1 = 0;
  }
  if (param_2 <= uVar1) {
    Player_Abd_SetBalance(param_1,uVar1 - param_2);
    return;
  }
  Player_Abd_SetBalance(param_1,0);
  return;
}
```

---

## 5. See also
- [`00612CD4_Player_Abd_DepositClamped.md`](00612CD4_Player_Abd_DepositClamped.md)
- [`types/BankABD.h`](../types/BankABD.h)
