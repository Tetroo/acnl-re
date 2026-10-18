# `Actor_RegisterAllActors` (0x001D3594)

## 1. Overview
- **Subsystem:** Actor / Actor Factory ECS
- **Role:** Registers the master actor registry tables (metadata table `0x00952FB0` and factory constructor table `0x00954DA4`) for all 669 actor classes in the game.
- **Address:** `0x001D3594`
- **Status:** `done`

## 2. Arguments
- `void` (registers global singleton tables).

## 3. Data Structures & Registry Mechanics
- **Total Actor Count:** 669 classes (`0x29D`).
- **Metadata Table (`0x00952FB0`):**
  - Stride per entry: **12 bytes** (`0x0C`).
  - `+0x00`: Actor ID (0..668).
  - `+0x04`: Pointer to ASCII class name string (e.g. `"AcPlayer"`, `"BsHandItem"`, `"AcStrcSymboltree"`).
  - `+0x08`: Category flags and memory heap identifier.
- **Factory Constructor Table (`0x00954DA4`):**
  - Stride per entry: **8 bytes** (`0x08`).
  - `+0x00`: Function pointer to primary actor constructor / allocator.
  - `+0x04`: Function pointer to actor destructor / cleanup routine.
- Passes parameters to [`Actor_SetRegistryPointers`](../functions/0051FDA4_Actor_SetRegistryPointers.md) (`0x0051FDA4`), storing pointers into registry descriptor `0x00974294`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Actor_RegisterAllActors(void)

{
  Actor_SetRegistryPointers(&DAT_00952fb0,&PTR_LAB_00954da4,0x29d);
  return;
}
```
