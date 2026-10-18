# Function: Town_HouseMoveFurnitureItem (0x0016DAF8)

## 1. Metadata
- **Address:** `0x0016DAF8`
- **Subsystem:** `Town` (Housing / Furniture Grid)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Town_HouseMoveFurnitureItem` relocates a furniture item from source coordinates $(X_1, Y_1)$ to destination coordinates $(X_2, Y_2)$ within a room.
It executes the following logic:
1. Obtains the source slot pointer via `FUN_002feb90(param_1, param_5, param_6, 0)`.
2. Queries the item definition table via `FUN_00535200()`.
3. Copies the primary 4-byte slot to the new position via `FUN_002fca24(param_2, iVar2, param_7, param_8, 0)`.
4. Overwrites the source slot with `DAT_0095afdc` (`0x7FFE` / `EMPTY_SLOT`).
5. Inspects item footprint byte `*(byte *)(iVar3 + 0x17) & 0xF`:
   - If `bVar1 == 1` (a $1 \times 2$ multi-tile furniture object), it also moves the secondary child tile at $(X_1 + \Delta X, Y_1 + \Delta Y) \to (X_2 + \Delta X, Y_2 + \Delta Y)$.
6. Reads the source tile occupancy bit via `Town_HouseTestTileBitmapBit` (`0x00581B74`).
7. Writes the occupancy bit to the destination tile via `Town_HouseSetTileBitmapBit` (`0x003197CC`).

---

## 3. Disassembly `[TOOL]`
```arm
0016daf8: e92d4ff0    push {r4, r5, r6, r7, r8, r9, sl, fp, lr}
0016dafc: e24dd014    sub  sp, sp, #0x14
0016db00: e59d4038    ldr  r4, [sp, #0x38]
0016db04: e59d503c    ldr  r5, [sp, #0x3c]
0016db08: e3a03000    mov  r3, #0
0016db0c: e1a00004    mov  r0, r4
0016db10: e1a01005    mov  r1, r5
0016db14: eb06441d    bl   FUN_002feb90
0016db18: e2506000    subs r6, r0, #0
0016db1c: 0a000035    beq  0016dbf8
0016db20: eb0ea1b6    bl   FUN_00535200
...
0016db54: e5d70017    ldrb r0, [r7, #0x17]
0016db58: e200000f    and  r0, r0, #0xf
0016db5c: e3500005    cmp  r0, #5
0016db60: 2a00000d    bcs  0016db9c
0016db64: e3500001    cmp  r0, #1
0016db68: 1a00000b    bne  0016db9c
...
0016dbf8: e28dd014    add  sp, sp, #0x14
0016dbfc: e8bd8ff0    pop  {r4, r5, r6, r7, r8, r9, sl, fp, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Town_HouseMoveFurnitureItem(undefined4 param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4,
                               int param_5, int param_6, int param_7, int param_8, int param_9, int param_10,
                               int param_11)
{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar2 = FUN_002feb90(param_1, param_5, param_6, 0);
  if (((iVar2 != 0) && (iVar3 = FUN_00535200(), iVar3 != 0)) &&
     ((iVar4 = FUN_00747724(), iVar4 != 4 || (param_11 == 0)))) {
    FUN_002fca24(param_2, iVar2, param_7, param_8, 0);
    FUN_002fca24(param_1, &DAT_0095afdc, param_5, param_6, 0);
    bVar1 = *(byte *)(iVar3 + 0x17) & 0xf;
    if ((bVar1 < 5) && (bVar1 == 1)) {
      FUN_002fca24(param_2, iVar2, param_9 + param_7, param_10 + param_8, 0);
      FUN_002fca24(param_1, &DAT_0095afdc, param_9 + param_5, param_10 + param_6, 0);
    }
    uVar5 = Town_HouseTestTileBitmapBit(param_5, param_6, 0, param_3);
    Town_HouseSetTileBitmapBit(param_7, param_8, 0, uVar5, param_4);
  }
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- `DAT_0095afdc`: Standard `EMPTY_SLOT` constant (`0x7FFE`).
- `bVar1 == 1`: $1 \times 2$ tile furniture.
- `param_9`, `param_10`: Offsets $\Delta X, \Delta Y$ for the secondary child slot.
