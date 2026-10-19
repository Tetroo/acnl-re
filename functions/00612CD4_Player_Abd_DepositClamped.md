# `Player_Abd_DepositClamped` (0x00612CD4)

## 1. Overview
- **Subsystem:** Player / Bank (ABD)
- **Role:** Deposits an amount of Bells into the player's obfuscated ABD savings account, validating the `0xBA` checksum, decrypting the balance via ROL32, checking for 32-bit addition overflow, and clamping the result to `param_3` (hardcoded to `999,999,999` Bells in game callers).
- **Address:** `0x00612CD4`
- **Status:** `done`

---

## 2. Arguments
- `param_1` (`uint*`): Pointer to the 8-byte `AbdAccount` structure located at `PlayerSaveData + 0x6B8C`.
- `param_2` (`uint`): Deposit amount in Bells.
- `param_3` (`uint`): Upper balance ceiling limit (passed as `999999999` / `0x3B9AC9FF` from callers `0x00305AD8` and `0x006BBF1C`).
- **Return Value:** `void`.

---

## 3. Account Structure & Cryptographic Protocol
The 8-byte ABD record layout:
- `+0x00` (`uint32`): Encrypted / ROL32-rotated balance word.
- `+0x04` (`uint16`): Random 16-bit key generated at write time (`0x002FF788(0x10000)`).
- `+0x06` (`uint8`): Random shift amount $S \in [0 \dots 25]$ (`0x002FF788(0x1A)`).
- `+0x07` (`uint8`): 1-byte checksum: $(B_0 + B_1 + B_2 + B_3 + 0xBA) \pmod{256}$.

### Step 1: Checksum Verification
`[TOOL]` Ghidra line 14:
$$\text{expected} = \left((u \gg 16) + (u \gg 8) + u + (u \gg 24) + 0xBA\right) \ \& \ 0xFF$$
If `*(byte*)(param_1 + 7) != expected`, the account data is treated as corrupted, and initial balance is set to `0`.

### Step 2: Decryption & Balance Recovery
`[TOOL]` Calls `Core_Bitwise_ShiftLeft64(uVar2, 0, 28 - S)`:
$$\text{rot} = \text{ROL32}(u, 28 - S)$$
$$\text{balance} = \text{rot} - (\text{key} + \text{0x8F187432})$$

### Step 3: Overflow & Clamping Check
- Computes `uVar2 + param_2` with 32-bit carry flag check (`CARRY4`).
- If `carry == 0` and `uVar2 + param_2 <= param_3`:
  Calls `Player_Abd_SetBalance(param_1, uVar2 + param_2)`.
- If overflow occurs or sum exceeds `param_3`:
  Calls `Player_Abd_SetBalance(param_1, param_3)`.

---

## 4. Decompiled Implementation (Ghidra 12.1.3 — fresh run 2026-10-19)
```c
void Player_Abd_DepositClamped(uint *param_1,uint param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  undefined8 uVar4;
  
  uVar2 = *param_1;
  if ((uint)*(byte *)((int)param_1 + 7) ==
      ((uVar2 >> 0x10) + (uVar2 >> 8) + uVar2 + (uVar2 >> 0x18) + 0xba & 0xff)) {
    uVar4 = Core_Bitwise_ShiftLeft64(uVar2,0,0x1c - (uint)*(byte *)((int)param_1 + 6));
    uVar2 = ((int)uVar4 + (int)((ulonglong)uVar4 >> 0x20)) - ((ushort)param_1[1] + 0x8f187432);
  }
  else {
    uVar2 = 0;
  }
  bVar3 = uVar2 + param_2 <= param_3;
  iVar1 = -((uint)CARRY4(uVar2,param_2) + (uint)!bVar3);
  if (-(uint)CARRY4(uVar2,param_2) < (uint)bVar3) {
    Player_Abd_SetBalance(param_1,uVar2 + param_2,iVar1);
    return;
  }
  Player_Abd_SetBalance(param_1,param_3,iVar1);
  return;
}
```

---

## 5. Verified Callers & Upper Limit Proof
- `0x00305AD8` (`Player_Abd_AddInterest`): Passes literal `999999999` (`[TOOL]`).
- `0x006BBF1C` (ABD ATM Auto-Deposit from player inventory): Passes literal `999999999` (`[TOOL]`).

## See also
- [`00612D80_Player_Abd_WithdrawClamped.md`](00612D80_Player_Abd_WithdrawClamped.md)
- [`types/BankABD.h`](../types/BankABD.h)
