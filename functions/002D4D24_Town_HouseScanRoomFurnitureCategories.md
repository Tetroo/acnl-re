# Function: Town_HouseScanRoomFurnitureCategories (0x002D4D24)

## 1. Metadata
- **Address:** `0x002D4D24`
- **Subsystem:** `Town` (Housing / Furniture Grid)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Town_HouseScanRoomFurnitureCategories` iterates over all furniture items placed inside a room, tallies them by category, and stores the resulting counts into the room header.
It executes two sequential 2D scanning passes:
1. **Pass 1 — Floor Grid ($10 \times 10$ slots):**
   - Base offset `param_1 + 0x62`.
   - Stride: 40 bytes per row (`uVar4 * 0x28 + uVar3 * 4`). Total $10 \times 10 \times 4 = 400$ bytes (`0x190`).
   - Copies the 4-byte slot via `Item_Copy4B` (`FUN_002fc9c4`).
   - If not empty (`!Item_Slot_IsEmpty`), retrieves item definition via `FUN_00535200`.
   - Checks tile occupancy bitmask at `param_1 + 0x22` via `Town_HouseTestTileBitmapBit(param_1 + 0x22, uVar3 + 3, uVar4 + 4, 0)`.
   - Maps category (0..9) via `FUN_0076753c` and increments `local_30[category]`.
2. **Pass 2 — Upper Layer / Wall / Tabletop Grid ($8 \times 8$ slots):**
   - Base offset `param_1 + 0x1F2`.
   - Stride: 32 bytes per row (`uVar4 * 0x20 + uVar3 * 4`). Total $8 \times 8 \times 4 = 256$ bytes (`0x100`).
   - Checks layer 1 occupancy bitmask at `param_1 + 0x22` via `Town_HouseTestTileBitmapBit(param_1 + 0x22, uVar3 + 4, uVar4 + 5, 1)`.
   - Tallies category into `local_30[category]`.
3. **Commit Pass:**
   - Iterates categories 0..9 and writes `local_30[i]` into `param_1 + i * 2` (`short[10]`) via `FUN_002d4b9c`.

---

## 3. Disassembly `[TOOL]`
```arm
002d4d24: e92d4ff8    push {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
002d4d28: e24dd038    sub  sp, sp, #0x38
002d4d2c: e1a06000    mov  r6, r0
002d4d30: e3a05000    mov  r5, #0
002d4d34: e1cd51bc    strh r5, [sp, #0x1c]
002d4d38: e1cd51be    strh r5, [sp, #0x1e]
...
002d4dac: eb11fb0d    bl   Town_HouseTestTileBitmapBit ; 0x00751be8
002d4db0: e3500000    cmp  r0, #0
002d4db4: 0a000008    beq  002d4ddc
002d4db8: e28d0004    add  r0, sp, #4
002d4dbc: eb1249de    bl   FUN_0076753c
...
002d4ef4: ebfffe5a    bl   FUN_002d4b9c
002d4ef8: e2877001    add  r7, r7, #1
002d4efc: e357000a    cmp  r7, #10
002d4f00: bafffffb    blt  002d4ef4
002d4f04: e28dd038    add  sp, sp, #0x38
002d4f08: e8bd8ff8    pop  {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Town_HouseScanRoomFurnitureCategories(int param_1)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  short local_30 [10];
  undefined1 auStack_1c [4];
  
  uVar4 = 0;
  local_30[0] = 0;
  local_30[1] = 0;
  local_30[2] = 0;
  local_30[3] = 0;
  local_30[4] = 0;
  local_30[5] = 0;
  local_30[6] = 0;
  local_30[7] = 0;
  local_30[8] = 0;
  local_30[9] = 0;
  
  // Floor Grid (10x10)
  do {
    uVar3 = 0;
    do {
      FUN_002fc9c4(auStack_1c, param_1 + uVar4 * 0x28 + uVar3 * 4 + 0x62);
      iVar1 = Item_Slot_IsEmpty(auStack_1c);
      if ((((iVar1 == 0) && (iVar1 = FUN_00535200(auStack_1c), iVar1 != 0)) &&
          (uVar2 = (*(byte *)(iVar1 + 0x1b) & 0x3f) >> 4, uVar2 < 4)) &&
         (((uVar2 != 0 && param_1 != -0x22 &&
           (iVar1 = Town_HouseTestTileBitmapBit(param_1 + 0x22, uVar3 + 3, uVar4 + 4, 0), iVar1 != 0)) &&
          (uVar2 = FUN_0076753c(auStack_1c), uVar2 < 10)))) {
        local_30[uVar2] = local_30[uVar2] + 1;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 10);
    uVar4 = uVar4 + 1;
  } while (uVar4 < 10);
  
  // Wall / Tabletop Grid (8x8)
  uVar4 = 0;
  do {
    uVar3 = 0;
    do {
      FUN_002fc9c4(auStack_1c, param_1 + uVar4 * 0x20 + uVar3 * 4 + 0x1f2);
      iVar1 = Item_Slot_IsEmpty(auStack_1c);
      if (((iVar1 == 0) && (iVar1 = FUN_00535200(auStack_1c), iVar1 != 0)) &&
         ((uVar2 = (*(byte *)(iVar1 + 0x1b) & 0x3f) >> 4, uVar2 < 4 &&
          (((uVar2 != 0 && param_1 != -0x22 &&
            (iVar1 = Town_HouseTestTileBitmapBit(param_1 + 0x22, uVar3 + 4, uVar4 + 5, 1), iVar1 != 0)) &&
           (uVar2 = FUN_0076753c(auStack_1c), uVar2 < 10)))))) {
        local_30[uVar2] = local_30[uVar2] + 1;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 8);
    uVar4 = uVar4 + 1;
  } while (uVar4 < 8);
  
  // Store Category Counts
  uVar4 = 0;
  do {
    FUN_002d4b9c(param_1, uVar4 & 0xff, (int)local_30[uVar4]);
    uVar4 = uVar4 + 1;
  } while ((int)uVar4 < 10);
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- `param_1 + 0x22`: 64-byte occupancy bitmask ($16 \times 16 \times 2$ layers).
- `param_1 + 0x62`: $10 \times 10 \times 4$-byte floor furniture grid (400 bytes).
- `param_1 + 0x1F2`: $8 \times 8 \times 4$-byte upper layer grid (256 bytes).
- `param_1 + 0x00`: Array of 10 category counts (`short[10]`) fed into lighting calculation.
