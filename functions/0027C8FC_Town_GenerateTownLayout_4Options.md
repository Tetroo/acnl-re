---
address: 0x0027C8FC
name: Town_GenerateTownLayout_4Options
subsystem: Town
tags: [town, generation, rover, layout, acres, rng, templates, done]
status: done
---

# `0027C8FC_Town_GenerateTownLayout_4Options` — 4 Town Layout Options Generator (Rover Sequence)

## Overview

Called during the prologue train sequence by `Town_GenerateTownOptions_Main` (`0x0027C2CC`).
Generates a fully validated candidate town layout for candidate index `param_2` $\in [0 \dots 3]$.
Operates as a 3-state state machine via global state variable `DAT_0095cf50` (0, 1, 2).

---

## 3-State Generation Pipeline `[TOOL]`

```mermaid
flowchart TD
    Start["Entry (param_1=field, param_2=option_idx)"] --> StateCheck{"DAT_0095cf50"}

    StateCheck -->|State 0| S0["State 0: Base Acre Layout & Structures"]
    S0 --> S0_Seed["Init XorShift128 from DAT_00ad4b90[param_2]"]
    S0_Seed --> S0_Grid["Town_InitTownGridAndAcres(field)"]
    S0_Grid --> S0_Props["Roll Grass Pattern (local_2c+1) & Style (local_2c+2) in [0..2]"]
    S0_Props --> S0_Tpl["Town_GenerateVillageFieldFromTemplate (Pick 1 of 56 templates)"]
    S0_Tpl --> S0_Water["Core_ConstructObject_0027D15C (Spawn Ocean Waterfall Acre)"]
    S0_Water --> S0_Bld["Place Embedded Acre Buildings (FUN_001de428 & FUN_00242020)"]
    S0_Bld --> S0_River["Try Place Bridge/River Feature (FUN_001db818)"]
    S0_River --> S0_Val{"State 0 Validation:<br/>Train Station == 1 (0x54..0x57)<br/>Town Hall == 1 (0x50..0x53)<br/>Plaza Tree == 1 (Category 0x0F)"}
    S0_Val -->|Pass| S0_Ok["DAT_0095cf50 = 1; return 0;"]
    S0_Val -->|Fail| S0_Retry["Reseed DAT_00ad4b90[param_2]; DAT_0095cf50 = 0; return 0;"]

    StateCheck -->|State 1| S1["State 1: Villager Houses & Re-Tail"]
    S1 --> S1_Vil["Town_PlaceInitial5Villagers(5, &rng) (Place 5 starting houses)"]
    S1_Vil --> S1_Retail["Place Re-Tail (0x5C) via Clearance Checker (FUN_001ddff4)"]
    S1_Retail --> S1_B59["Place Building 0x59 at Acre Cat 1 (Tile 8, 6)"]
    S1_B59 --> S1_Val{"State 1 Validation:<br/>Villager Houses == 5 (0x08..0x11)<br/>Re-Tail == 1 (0x5C)"}
    S1_Val -->|Pass| S1_Ok["DAT_0095cf50 = 2; return 0;"]
    S1_Val -->|Fail| S1_Retry["Reseed DAT_00ad4b90[param_2]; DAT_0095cf50 = 0; return 0;"]

    StateCheck -->|State 2| S2["State 2: Finalize"]
    S2 --> S2_Done["Bind graphic resources & return 1 (Loop terminates)"]
```

---

## Decompiled Code (Ghidra 12.1.3 - Byte-Exact) `[TOOL]`

```c
undefined4 Town_GenerateTownLayout_4Options(int param_1,uint param_2)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  char *pcVar8;
  undefined2 *puVar9;
  undefined2 *puVar10;
  uint uVar11;
  int iVar12;
  undefined4 uVar13;
  int iVar14;
  int iVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  uint uVar18;
  uint uVar19;
  uint local_2c0;
  undefined4 local_2bc;
  ushort uStack_2b8;
  byte abStack_2b6 [6];
  undefined1 auStack_2b0 [8];
  char local_2a8;
  undefined1 auStack_2a0 [8];
  undefined1 auStack_298 [16];
  undefined1 uStack_288;
  undefined4 uStack_20c;
  undefined4 uStack_208;
  int iStack_204;
  int iStack_58;
  undefined4 uStack_4c;
  undefined4 *local_38;
  undefined1 auStack_34 [8];
  int local_2c;
  uint uStack_28;
  
  local_2c = param_1;
  uStack_28 = param_2;
  iVar5 = FUN_002fe85c(1);
  local_38 = &DAT_00ad4b90 + param_2;
  if (DAT_0095cf50 == 0) {
    puVar6 = &DAT_00ad4b90;
    if (param_2 < 4) {
      puVar6 = local_38;
    }
    uVar13 = *puVar6;
    Core_Prng_InitXorShift128(&DAT_00ad4ec8,uVar13);
    FUN_00240594();
    FUN_00240014(1);
    FUN_002e5a50();
    InitTownGridAndAcres(local_2c);
    iVar15 = Core_ErrorAbortHandler();
    FUN_005ccc50(iVar15 + 0x4be00);
    uVar7 = Core_Prng_NextXorShift128(&DAT_00ad4ec8);
    *(char *)(local_2c + 1) = (char)((ulonglong)uVar7 * 3 >> 0x20);
    uVar7 = Core_Prng_NextXorShift128(&DAT_00ad4ec8);
    *(char *)(local_2c + 2) = (char)((ulonglong)uVar7 * 3 >> 0x20);
    pcVar8 = &DAT_0095cf54;
    if (param_2 < 4) {
      pcVar8 = &DAT_0095cf54 + param_2;
    }
    cVar1 = *pcVar8;
    if (cVar1 == '\0') {
      Town_GenerateVillageFieldFromTemplate(local_2c,&DAT_00ad4ec8);
      uVar17 = 0x9b;
      uVar16 = 0x9a;
    }
    else {
      Town_GenerateVillageFieldFromTemplate(local_2c,&DAT_00ad4ec8);
      uVar17 = 0xa5;
      uVar16 = 0xa4;
    }
    local_2c0 = (uint)(cVar1 != '\0');
    Core_ConstructObject_0027D15C(local_2c,uVar13,uVar16,uVar17);
    uVar7 = 0;
    do {
      uVar18 = 0;
      do {
        puVar9 = (undefined2 *)FUN_00317184(iVar5,uVar18,uVar7);
        if (puVar9 != (undefined2 *)0x0) {
          puVar10 = (undefined2 *)FUN_0075cbb0(local_2c,uVar18,uVar7);
          *puVar9 = *puVar10;
        }
        uVar18 = uVar18 + 1;
      } while (uVar18 < 7);
      uVar7 = uVar7 + 1;
    } while (uVar7 < 6);
    uVar7 = 0;
    do {
      uVar18 = 0;
      do {
        iVar15 = FUN_0061274c(uVar18,uVar7);
        if (iVar15 != 0) {
          uVar13 = func_0x002faee0(local_2c,uVar18,uVar7);
          iVar15 = FUN_00317184(iVar5,uVar18 + 1,uVar7 + 1);
          if (iVar15 != 0) {
            FUN_0057ac78(iVar15,uVar13,0);
          }
        }
        uVar18 = uVar18 + 1;
      } while (uVar18 < 5);
      uVar7 = uVar7 + 1;
    } while (uVar7 < 4);
    uVar13 = func_0x006127a0(local_2c);
    *(undefined4 *)(iVar5 + 0x28) = uVar13;
    FUN_006f8ec4(1);
    func_0x006a5f98();
    uVar7 = 1;
    iStack_58 = local_2c;
    do {
      uVar18 = 1;
      do {
        uStack_4c = func_0x006126cc(iStack_58,uVar18 - 1,uVar7 - 1);
        puVar9 = (undefined2 *)FUN_0075cbb0(iStack_58,uVar18,uVar7);
        uVar11 = FUN_006e3b60(&local_2c0,600,*puVar9);
        uVar19 = 0;
        if (uVar11 != 0) {
          do {
            iVar5 = uVar19 * 6;
            uVar2 = *(undefined1 *)((int)&local_2bc + iVar5);
            uVar3 = *(undefined1 *)((int)&local_2bc + iVar5 + 1);
            uVar13 = FUN_002fcc14(auStack_34,*(undefined2 *)((int)&local_2c0 + iVar5));
            FUN_002fcc78(uStack_4c,uVar13,uVar2,uVar3);
            uVar19 = uVar19 + 1;
          } while (uVar19 < uVar11);
        }
        uVar18 = uVar18 + 1;
      } while (uVar18 < 6);
      uVar7 = uVar7 + 1;
    } while (uVar7 < 5);
    uVar7 = 1;
    iStack_204 = local_2c;
    uStack_20c = 0;
    uStack_208 = 0;
    do {
      uVar18 = 1;
      do {
        puVar9 = (undefined2 *)FUN_0075cbb0(iStack_204,uVar18,uVar7);
        uVar11 = FUN_001de428(&uStack_2b8,0xa0,*puVar9);
        uVar19 = 0;
        if (uVar11 != 0) {
          do {
            iVar5 = uVar19 * 4;
            local_2bc = (uint)abStack_2b6[iVar5 + 1];
            local_2c0 = (uint)abStack_2b6[iVar5];
            uVar4 = *(ushort *)(abStack_2b6 + iVar5 + -2);
            FUN_006a5ed8(&uStack_20c,&uStack_208,uVar18,uVar7);
            FUN_00242020(uStack_20c,uStack_208,uVar4 & 0xff);
            uVar19 = uVar19 + 1;
          } while (uVar19 < uVar11);
        }
        uVar18 = uVar18 + 1;
      } while (uVar18 < 6);
      uVar7 = uVar7 + 1;
    } while (uVar7 < 5);
    Town_Template_PlaceBridge(&local_2c0,0,&DAT_00ad4ec8);
    uVar13 = FUN_003145a4(0);
    iVar5 = 0;
    FUN_003145bc(auStack_2b0,uVar13);
    FUN_0031463c(auStack_298,uVar13);
    iVar15 = FUN_003146a4(auStack_298,auStack_2b0);
    while (iVar15 != 0) {
      iVar15 = Town_ValidateIsTrainStation(uStack_288);
      if (iVar15 != 0) {
        iVar5 = iVar5 + 1;
      }
      FUN_003146f8(auStack_298);
      iVar15 = FUN_003146a4(auStack_298,auStack_2b0);
    }
    iVar15 = 0;
    FUN_003145bc(auStack_298,uVar13);
    FUN_0031463c(auStack_2b0,uVar13);
    iVar14 = FUN_003146a4(auStack_2b0,auStack_298);
    while (iVar14 != 0) {
      iVar14 = Town_ValidateIsTownHall(auStack_2a0[0]);
      if (iVar14 != 0) {
        iVar15 = iVar15 + 1;
      }
      FUN_003146f8(auStack_2b0);
      iVar14 = FUN_003146a4(auStack_2b0,auStack_298);
    }
    iVar14 = 0;
    FUN_003145bc(auStack_2a0,uVar13);
    FUN_0031463c(&uStack_2b8,uVar13);
    iVar12 = FUN_003146a4(&uStack_2b8,auStack_2a0);
    while (iVar12 != 0) {
      iVar12 = Town_ValidateIsPlazaTree(local_2a8);
      if (iVar12 != 0) {
        iVar14 = iVar14 + 1;
      }
      FUN_003146f8(&uStack_2b8);
      iVar12 = FUN_003146a4(&uStack_2b8,auStack_2a0);
    }
    if (iVar14 == 1 && (iVar5 == 1 && iVar15 == 1)) {
      DAT_0095cf50 = 1;
      return 0;
    }
    DAT_0095cf50 = 0;
    uVar13 = FUN_002ff788(0x7fffffff);
  }
  else {
    if (DAT_0095cf50 != 1) {
      if (DAT_0095cf50 != 2) {
        DAT_0095cf50 = 0;
        return 1;
      }
      uVar13 = FUN_005b0a60(&uStack_2b8,&DAT_0095cf58);
      iVar15 = DAT_00ad4cc8;
      do {
        if (iVar15 == 0) {
          iVar15 = 0;
LAB_0027d0f8:
          FUN_006f7f48(iVar5,iVar15);
          FUN_002faec0(&uStack_2b8);
          FUN_002e389c(...);
          return 1;
        }
        iVar14 = FUN_00754aec(uVar13,iVar15 + 0xc);
        if (iVar14 != 0) {
          iVar15 = iVar15 + 0x14;
          goto LAB_0027d0f8;
        }
        iVar15 = *(int *)(iVar15 + 8);
      } while( true );
    }
    Town_PlaceInitial5Villagers(5,&DAT_00ad4ec8);
    FUN_001ddff4(&local_2c0,&DAT_00ad4ec8);
    local_2bc = 0;
    local_2c0 = 0;
    FUN_006f979c(&local_2bc,&local_2c0);
    FUN_00242020(local_2bc,local_2c0,0x59);
    uVar13 = FUN_003145a4(0);
    iVar5 = 0;
    FUN_003145bc(auStack_298,uVar13);
    FUN_0031463c(&uStack_2b8,uVar13);
    iVar15 = FUN_003146a4(&uStack_2b8,auStack_298);
    while (iVar15 != 0) {
      iVar15 = Town_ValidateIsVillagerHouse(local_2a8);
      if (iVar15 != 0) {
        iVar5 = iVar5 + 1;
      }
      FUN_003146f8(&uStack_2b8);
      iVar15 = FUN_003146a4(&uStack_2b8,auStack_298);
    }
    iVar15 = 0;
    FUN_003145bc(auStack_2a0,uVar13);
    FUN_0031463c(&uStack_2b8,uVar13);
    iVar14 = FUN_003146a4(&uStack_2b8,auStack_2a0);
    while (iVar14 != 0) {
      if (local_2a8 == '\\') {
        iVar15 = iVar15 + 1;
      }
      FUN_003146f8(&uStack_2b8);
      iVar14 = FUN_003146a4(&uStack_2b8,auStack_2a0);
    }
    if (iVar15 == 1 && iVar5 == 5) {
      DAT_0095cf50 = 2;
      return 0;
    }
    DAT_0095cf50 = 0;
    uVar13 = FUN_002ff788(0x7fffffff);
  }
  puVar6 = &DAT_00ad4b90;
  if (param_2 < 4) {
    puVar6 = local_38;
  }
  *puVar6 = uVar13;
  return 0;
}
```

---

## Validation Criteria Details `[TOOL]`

1. **State 0 Validation Counters:**
   - `iVar5`: `Town_ValidateIsTrainStation(id)` (`0x006cb9c4`) verifies `id in [0x54, 0x55, 0x56, 0x57]` $\to$ **Count == 1**.
   - `iVar15`: `Town_ValidateIsTownHall(id)` (`0x006cb9a0`) verifies `id in [0x50, 0x51, 0x52, 0x53]` $\to$ **Count == 1**.
   - `iVar14`: `Town_ValidateIsPlazaTree(id)` (`0x006cb97c`) verifies `DAT_0088abc4[id] == 0x0F` $\to$ **Count == 1**.
   - **Condition:** `if (iVar14 == 1 && iVar5 == 1 && iVar15 == 1)`.
2. **State 1 Validation Counters:**
   - `iVar5`: `Town_ValidateIsVillagerHouse(id)` (`0x006c9c74`) verifies `id in DAT_0088d378` (8..17) $\to$ **Count == 5**.
   - `iVar15`: Checks for Re-Tail shop `id == 0x5C` (`'\\'`) $\to$ **Count == 1**.
   - **Condition:** `if (iVar15 == 1 && iVar5 == 5)`.
3. **Failure Behavior:**
   - If either validation check fails:
     - `DAT_0095cf50` is reset to 0.
     - A new random seed is rolled via `FUN_002ff788(0x7fffffff)`.
     - Seed is written back to `DAT_00ad4b90[param_2]`.
     - Returns 0, triggering another pass in `Town_GenerateTownOptions_Main`.
