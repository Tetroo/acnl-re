# `Save_GetActivePlayerIndexFromManager` (0x0075D000)

## 1. Overview
- **Subsystem:** Save / Session Management
- **Role:** Retrieves the 0-based index (0, 1, 2, or 3) of the active player resident currently loaded in the world session from the save manager context.
- **Address:** `0x0075D000`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to global game save manager context.
- **Return Value:** `undefined1` (`uint8_t`): Active player slot index (0..3). Defaults to `0` (Player 0 / Mayor) if uninitialized or session inactive.

## 3. Algorithm
1. Checks session activity flag: `*(char*)(param_1 + 0x132AC) != 0`.
2. Checks session validity byte: `*(byte*)(param_1 + 0x132AE) != 0`.
3. If both are non-zero:
   - Returns slot index: `*(uint8_t*)(param_1 + 0x13268)`.
4. Else:
   - Returns fallback `0`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 Save_GetActivePlayerIndexFromManager(int param_1)

{
  undefined1 uVar1;
  uint uVar2;
  bool bVar3;
  
  uVar2 = param_1 + 0x13200;
  bVar3 = *(char *)(param_1 + 0x132ac) != '\0';
  if (bVar3) {
    uVar2 = (uint)*(byte *)(param_1 + 0x132ae);
  }
  if (bVar3 && uVar2 != 0) {
    uVar1 = *(undefined1 *)(param_1 + 0x13268);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
```
