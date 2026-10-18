---
address: 0x0027C2CC
name: Town_GenerateTownOptions_Main
subsystem: Town
tags: [town, generation, rover, train, prologue, templates, done]
status: done
---

# `0027C2CC_Town_GenerateTownOptions_Main` — Master Town Generation Driver

## Overview

Called during the prologue sequence on the train with Rover (Node 123 in `NPC_Rover_Train.msbf`).
This function drives the generation of the candidate town layout for the selected option index (`param_2` $\in [0 \dots 3]$).

---

## Call Tree & Flow

```text
FUN_005cb6e0 / FUN_005cbe10 / FUN_005cc610 (Train Map Selection Menu)
└── Town_GenerateTownOptions_Main (0x0027C2CC)
    ├── 1. Load RomFS Templates & Textures:
    │   ├── "Bg/Outdoor/Textures/GrassBaldness.bcres"
    │   ├── "TemplateData/village/sea_side_left.bin"  (2,240 bytes, 56 templates) -> DAT_00ad4ce8
    │   └── "TemplateData/village/sea_side_right.bin" (2,240 bytes, 56 templates) -> DAT_00ad4dd8
    ├── 2. Layout Generation Retry Loop:
    │   do {
    │       success = Town_GenerateTownLayout_4Options(field_buffer, option_index);
    │   } while (success == 0);
    └── 3. Cleanup & Resource Release:
        ├── Flush pending state transitions
        └── Unload template buffers (FUN_002ee9b0)
```

---

## Decompiled Code (Ghidra 12.1.3 - Byte-Exact) `[TOOL]`

```c
void Town_GenerateTownOptions_Main(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 auStack_18 [8];
  
  uVar2 = FUN_00304638(DAT_00974338);
  if (DAT_00ad4ba4 == 0) {
    FUN_00814518(&DAT_00ad4ba0,uVar2,0x32000);
  }
  FUN_00814354(auStack_18,&DAT_00ad4ba0,"Bg/Outdoor/Textures/GrassBaldness.bcres",0);
  FUN_005b0a84(&DAT_0095cf58,auStack_18);
  FUN_00754adc(&DAT_0095cf58);
  FUN_002ee92c(&DAT_00ad4ce8,"TemplateData/village/sea_side_left.bin",uVar2);
  FUN_002ee92c(&DAT_00ad4dd8,"TemplateData/village/sea_side_right.bin",uVar2);
  do {
    iVar3 = Town_GenerateTownLayout_4Options(param_1,param_2);
    iVar1 = DAT_00ad4cc8;
  } while (iVar3 == 0);
  for (; iVar3 = DAT_00ad4ce0, iVar1 != 0; iVar1 = *(int *)(iVar1 + 8)) {
    FUN_005b0a50(iVar1 + 0xc);
    Core_FlushPendingStateTransition(iVar1 + 0x14);
  }
  for (; iVar3 != 0; iVar3 = *(int *)(iVar3 + 8)) {
    FUN_005b0a50(iVar3 + 0xc);
    Core_FlushPendingStateTransition(iVar3 + 0x14);
  }
  FUN_0013249c(&DAT_00ad4cc4);
  FUN_0013249c(&DAT_00ad4cd0);
  FUN_0013249c(&DAT_00ad4cdc);
  FUN_0013f158(&DAT_00ad4cd0,&DAT_00ad4ba8);
  Core_ReleaseVtableObject(&DAT_00ad4ba0);
  FUN_002ee9b0(&DAT_00ad4ce8);
  FUN_002ee9b0(&DAT_00ad4dd8);
  return;
}
```

---

## Detailed Mechanics `[TOOL]`

1. **Template Files:**
   - `sea_side_left.bin`: 2,240 bytes = $56 \times 40$ bytes ($56$ pre-authored river templates for towns with ocean on the west side).
   - `sea_side_right.bin`: 2,240 bytes = $56 \times 40$ bytes ($56$ pre-authored river templates for towns with ocean on the east side).
   - Loaded into template objects at `DAT_00ad4ce8` and `DAT_00ad4dd8` via `FUN_002ee92c`.
2. **Generation Loop:**
   - Calls `Town_GenerateTownLayout_4Options(param_1, param_2)`.
   - `Town_GenerateTownLayout_4Options` executes a 3-state state machine (`DAT_0095cf50` = 0, 1, 2).
   - Returns `0` while continuing state transitions or retrying on validation failure; returns `1` when State 2 completes successfully.
   - Loop terminates only when candidate layout `param_2` passes all structural and villager validation criteria.
