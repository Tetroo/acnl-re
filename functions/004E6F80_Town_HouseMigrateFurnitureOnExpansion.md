# Function: Town_HouseMigrateFurnitureOnExpansion (0x004E6F80)

## 1. Metadata
- **Address:** `0x004E6F80`
- **Subsystem:** `Town` (Housing / Furniture Migration)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Town_HouseMigrateFurnitureOnExpansion` adjusts the coordinates of placed furniture whenever a room expands ($4 \times 4 \to 6 \times 6$ or $6 \times 6 \to 8 \times 8$).
Because rooms expand outward symmetrically within the $16 \times 16$ tile coordinate space, furniture placed adjacent to perimeter walls must be shifted so that wall-mounted items and bordering furniture remain aligned with the newly enlarged walls.

The function operates on:
- `param_1`: Target room size tier (3 for $6 \times 6$, 4 for $8 \times 8$). If `param_1 != 3 && param_1 != 4`, the function immediately aborts.
- `param_2`: Room index:
  - Cases 0, 1, 2, 5: Main Floor, 2nd Floor, Basement, Back Room.
  - Case 3: Right Room (East Wing).
  - Case 4: Left Room (West Wing).
- `param_3`: House / player context.

It sets up the boundary iteration limits across 3 directional passes:
1. Horizontal wall migration: shifts slots via `Town_HouseMoveFurnitureItem` (`0x0016DAF8`) with delta $X=+1$.
2. Vertical wall migration: shifts slots with delta $Y=+1$.
3. Negative directional shift: shifts slots with delta $Y=-1$.

---

## 3. Disassembly `[TOOL]`
```arm
004e6f80: e92d4ff0    push {r4, r5, r6, r7, r8, r9, sl, fp, lr}
004e6f84: e24dd044    sub  sp, sp, #0x44
004e6f88: e3500003    cmp  r0, #3
004e6f8c: 13500004    cmpne r0, #4
004e6f90: 1a0000da    bne  004e7300
004e6f94: e1a04000    mov  r4, r0
004e6f98: e1a06001    mov  r6, r1
004e6f9c: e1a05002    mov  r5, r2
004e6fa0: eb084d1f    bl   FUN_006fa424
004e6fa4: ebf85e2c    bl   FUN_002fe85c
...
004e7278: eb026a1e    bl   Town_HouseMoveFurnitureItem ; 0x0016daf8
004e727c: e2888001    add  r8, r8, #1
004e7280: e1580007    cmp  r8, r7
004e7284: dafffffa    ble  004e7274
...
004e7300: e28dd044    add  sp, sp, #0x44
004e7304: e8bd8ff0    pop  {r4, r5, r6, r7, r8, r9, sl, fp, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Town_HouseMigrateFurnitureOnExpansion(int param_1, undefined4 param_2, undefined4 param_3)
{
  bool bVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined4 uVar9;
  int iVar10;
  uint local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  uint local_4c;
  undefined4 local_48;
  uint local_34;
  
  if (param_1 != 3 && param_1 != 4) {
    return;
  }
  FUN_006fa424(param_3, param_2);
  iVar3 = FUN_002fe85c();
  if (iVar3 == 0) {
    return;
  }
  iVar10 = 0;
  bVar2 = false;
  bVar1 = false;
  local_34 = 0;
  local_5c = 0;
  uVar5 = 0;
  uVar7 = 0;
  uVar8 = 0;
  uVar6 = 0;
  uVar9 = 0;
  local_50 = 0;
  local_58 = 0;
  local_48 = 0;
  local_4c = 0;
  local_54 = 0;
  switch(param_2) {
  case 0:
  case 1:
  case 2:
  case 5:
    bVar1 = true;
    bVar2 = true;
    iVar10 = 1;
    if (param_1 == 3) { // 6x6 expansion
      local_50 = 10;
      uVar7 = 9;
      local_58 = 5;
      local_34 = 9;
      local_48 = 0xb;
      uVar5 = 6;
      uVar6 = 0xc;
      uVar9 = 6;
      local_54 = 4;
      local_5c = 9;
      uVar8 = 8;
    }
    else { // 8x8 expansion
      if (param_1 != 4) goto switchD_004e7014_default;
      local_50 = 0xb;
      local_34 = 7;
      uVar6 = 0xc;
      uVar5 = 5;
      uVar7 = 10;
      local_58 = 4;
      local_48 = 0xc;
LAB_004e7304:
      local_5c = 7;
      uVar9 = 4;
      local_54 = 3;
      uVar8 = 6;
    }
    break;
  case 3: // Right Room
    bVar1 = true;
    iVar10 = 1;
    if (param_1 == 3) {
      uVar8 = 8;
      local_34 = 9;
      uVar7 = 7;
      uVar9 = 6;
      local_48 = 10;
      local_50 = 8;
    }
    else {
      if (param_1 != 4) goto switchD_004e7014_default;
      local_50 = 10;
      local_34 = 7;
      uVar7 = 9;
      uVar8 = 6;
      uVar9 = 4;
      local_48 = 0xc;
    }
    uVar6 = 0xc;
    uVar5 = 4;
    goto switchD_004e7014_default;
  case 4: // Left Room
    bVar2 = true;
    iVar10 = 1;
    if (param_1 != 3) {
      if (param_1 != 4) goto switchD_004e7014_default;
      uVar5 = 6;
      uVar7 = 0xb;
      local_58 = 5;
      goto LAB_004e7304;
    }
    uVar5 = 8;
    local_58 = 7;
    uVar7 = 0xb;
    uVar9 = 6;
    local_54 = 5;
    local_5c = 9;
    uVar8 = uVar5;
    break;
  default:
    goto switchD_004e7014_default;
  }
  bVar2 = true;
  local_4c = 0xc;
  iVar10 = 1;
switchD_004e7014_default:
  uVar4 = FUN_006fa2ac(param_3, param_2);
  if ((iVar10 != 0) && (uVar5 <= uVar7)) {
    do {
      Town_HouseMoveFurnitureItem(iVar3, iVar3, uVar4, uVar4, uVar5, uVar8, uVar5, uVar9, 1, 0, 0);
      uVar5 = uVar5 + 1;
    } while ((int)uVar5 <= (int)uVar7);
  }
  if ((bVar1) && (local_34 <= uVar6)) {
    do {
      Town_HouseMoveFurnitureItem(iVar3, iVar3, uVar4, uVar4, local_50, local_34, local_48, local_34, 0, 1, 0);
      local_34 = local_34 + 1;
    } while ((int)local_34 <= (int)uVar6);
  }
  if ((bVar2) && (local_5c <= local_4c)) {
    do {
      Town_HouseMoveFurnitureItem(iVar3, iVar3, uVar4, uVar4, local_58, local_4c, local_54, local_4c, 0, -1, 0);
      local_4c = local_4c - 1;
    } while ((int)local_5c <= (int)local_4c);
  }
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- Coordinates in the $16 \times 16$ tile space:
  - $4 \times 4$: Bounds $[6..9] \times [6..9]$.
  - $6 \times 6$: Bounds $[5..10] \times [5..10]$.
  - $8 \times 8$: Bounds $[4..11] \times [4..11]$.
- `Town_HouseMoveFurnitureItem`: Reallocates the 4-byte slot from source coordinates to destination coordinates and synchronizes the occupancy bitmask.
