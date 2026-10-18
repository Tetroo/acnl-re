# `Actor_SetRegistryPointers` (0x0051FDA4)

## 1. Overview
- **Subsystem:** Actor / Actor Factory ECS
- **Role:** Atomically stores the metadata table pointer, factory constructor pointer, and total actor count into the global actor registry structure `0x00974294`.
- **Address:** `0x0051FDA4`
- **Status:** `done`

## 2. Arguments
- `r0` (`param_1`): Pointer to metadata array (`0x00952FB0`).
- `r1` (`param_2`): Pointer to factory table array (`0x00954DA4`).
- `r2` (`param_3`): Total registered actor classes (`0x29D` = 669).

## 3. Algorithm & Behavior
Stores `r0, r1, r2` using ARM block transfer instruction `stmia r3, {r0, r1, r2}` where `r3` points to global registry descriptor `0x00974294`:
- `*(uint32_t*)(0x00974294 + 0x00) = param_1` (Metadata pointer)
- `*(uint32_t*)(0x00974294 + 0x04) = param_2` (Factory methods pointer)
- `*(uint32_t*)(0x00974294 + 0x08) = param_3` (Total count = 669)

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Actor_SetRegistryPointers(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  DAT_00974294 = param_1;
  DAT_00974298 = param_2;
  DAT_0097429c = param_3;
  return;
}
```
