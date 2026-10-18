# Function: Town_HouseUpgradeRoomSize (0x0010B9B0)

## 1. Metadata
- **Address:** `0x0010B9B0`
- **Subsystem:** `Town` (Housing / Interior Engine)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Town_HouseUpgradeRoomSize` is executed during the 6:00 AM daily turnover or room construction completion to apply pending player house room size expansions.
It inspects the room expansion pending flag at offset `+0x1F` of the 770-byte (`0x302`) `RoomRecord` via `Town_HouseIsRoomExpansionPending(param_1)`. If an expansion is scheduled:
1. Reads current room tier byte `bVar1` from `*(byte*)(param_1 + 0x1E)`.
2. Advances room tier:
   - If `bVar1 == 0` ($4 \times 4$), advances to `2` ($6 \times 6$).
   - If `bVar1 <= 3`, increments `bVar1 = bVar1 + 1` (e.g. tier 2 $6 \times 6 \to 3$ $8 \times 8$).
3. Stores new room tier back to `*(byte*)(param_1 + 0x1E)`.
4. Invokes `Town_HouseMigrateFurnitureOnExpansion` (`0x004E6F80`) to move furniture along expanding boundary walls.
5. Clears the expansion pending flag: `*(undefined1*)(param_1 + 0x1F) = 0`.
6. Triggers house state update via `FUN_002fb8b4` and `FUN_003051bc(iVar2 + 0x5700, 1)`.

---

## 3. Disassembly `[TOOL]`
```arm
0010b9b0: e92d40f8    push {r3, r4, r5, r6, r7, lr}
0010b9b4: e1a05001    mov  r5, r1
0010b9b8: e1a06002    mov  r6, r2
0010b9bc: e1a04000    mov  r4, r0
0010b9c0: e1a07003    mov  r7, r3
0010b9c4: eb0724d6    bl   FUN_002d4d24
0010b9c8: e1a00004    mov  r0, r4
0010b9cc: e1a01007    mov  r1, r7
0010b9d0: eb072481    bl   FUN_002d4bdc
0010b9d4: e3570000    cmp  r7, #0
0010b9d8: da00000a    ble  0010ba08
0010b9dc: e1a00004    mov  r0, r4
0010b9e0: eb184e5e    bl   Town_HouseIsRoomExpansionPending
0010b9e4: e3500000    cmp  r0, #0
0010b9e8: 0a000006    beq  0010ba08
0010b9ec: e5d4001e    ldrb r0, [r4, #0x1e]
0010b9f0: e3500000    cmp  r0, #0
0010b9f4: 03a00002    moveq r0, #2
0010b9f8: 13500003    cmpne r0, #3
0010b9fc: 92800001    addls r0, r0, #1
0010ba00: e5c4001e    strb r0, [r4, #0x1e]
0010ba04: e1a01006    mov  r1, r6
0010ba08: e1a02005    mov  r2, r5
0010ba0c: eb0f6d5b    bl   FUN_004e6f80
0010ba10: e3a00000    mov  r0, #0
0010ba14: e5c4001f    strb r0, [r4, #0x1f]
0010ba18: e1a00005    mov  r0, r5
0010ba1c: eb07bfec    bl   FUN_002fb8b4
0010ba20: e2504000    subs r4, r0, #0
0010ba24: 12840c57    addne r0, r4, #0x5700
0010ba28: 13a01001    movne r1, #1
0010ba2c: 1b07e5e2    blne FUN_003051bc
0010ba30: e8bd80f8    pop  {r3, r4, r5, r6, r7, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Town_HouseUpgradeRoomSize(int param_1, undefined1 param_2, undefined1 param_3, int param_4)
{
  byte bVar1;
  int iVar2;
  
  FUN_002d4d24();
  thunk_FUN_002d4bdc(param_1, param_4);
  if (param_4 < 1) {
    return;
  }
  iVar2 = Town_HouseIsRoomExpansionPending(param_1);
  if (iVar2 == 0) {
    return;
  }
  bVar1 = *(byte *)(param_1 + 0x1e);
  if (bVar1 == 0) {
    bVar1 = 2; // 4x4 -> 6x6
  }
  else {
    if (3 < bVar1) goto LAB_0010b9e2;
    bVar1 = bVar1 + 1; // 6x6 -> 8x8
  }
  *(byte *)(param_1 + 0x1e) = bVar1;
LAB_0010b9e2:
  FUN_004e6f80(bVar1, param_3, param_2);
  *(undefined1 *)(param_1 + 0x1f) = 0; // Clear expansion pending
  iVar2 = FUN_002fb8b4(param_2);
  if (iVar2 != 0) {
    FUN_003051bc(iVar2 + 0x5700, 1);
  }
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- `param_1`: Base pointer to `RoomRecord` (`0x302` / 770 bytes).
- `+0x1E`: Room size tier (0 = 4x4, 2 = 6x6, 3 = 8x8).
- `+0x1F`: Remodel / expansion pending flag (1 = expansion due at 6:00 AM).
- `FUN_004e6f80`: Furniture coordinate migrator for room walls.
