# `Msbt_CalculateLabelHash` (0x00159DE4)

## 1. Overview
- **Subsystem:** Script / Message Studio Text (MSBT)
- **Role:** Computes the multiplicative label hash for hash bucket lookup in the `LBL1` section of Nintendo MSBT files.
- **Address:** `0x00159DE4`
- **Status:** `done`

## 2. Arguments
- `label` (`const char*`, in `r0` / `r12`): Null-terminated ASCII label string (e.g., `"Talk_Rover_Train_01"`).
- `bucket_count` (`uint32_t`, in `r1`): Number of hash buckets declared in the `LBL1` section header.
- **Return Value:** `uint32_t` (`r0`): Bucket index `hash % bucket_count`.

## 3. Algorithm & Bitwise Ground Truth
- Initial accumulator: `hash = 0`.
- For each character `c` in `label`:
  $$\text{hash} = c + \text{hash} \times 1170$$
  In ARM assembly, the multiplication by `1170` (`0x492`) is implemented as:
  1. `r0 = r0 + (r0 << 6)` $\implies 65 \times r0$
  2. `r0 = r0 + (r0 << 3)` $\implies 9 \times 65 \times r0 = 585 \times r0$
  3. `r0 = c + (r0 << 1)` $\implies 2 \times 585 \times r0 + c = 1170 \times r0 + c$
- Modulo division:
  Dispatches to software division helper `__aeabi_uidivmod(hash, bucket_count)` at `0x002F8690`.
  Returns remainder from `r1` (`extraout_r1`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
uint Msbt_CalculateLabelHash(char *label,uint bucket_count)

{
  int iVar1;
  uint extraout_r1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; label[iVar2] != 0; iVar2 = iVar2 + 1) {
    iVar1 = (int)label[iVar2] + iVar1 * 0x492;
  }
  FUN_002f8690(iVar1);
  return extraout_r1;
}
```
