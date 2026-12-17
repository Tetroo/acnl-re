# 0x004A7244 — `ResShape_InitializeVertexBuffers`

- **Address:** `0x004A7244`
- **Subsystem:** `Gfx` / `Res`
- **Status:** `done`
- **Source:** `[TOOL]` Ghidra decompile of `exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)

---

## Overview

Initializes the 6 vertex stream buffers in a 3DS `ResShapeData` model shape object. Verifies that each referenced buffer contains the valid vertex buffer magic (`0x40000000`), processes each stream via `FUN_004a676c`, and validates the GPU stream descriptors via `FUN_004a5568`.

The 6 stream buffer offsets in `ResShapeData` correspond to:
- `+0x00`: Position stream (`posBufferRelPtr`)
- `+0x04`: Normal stream (`normBufferRelPtr`)
- `+0x08`: Tangent stream (`tangentBufferRelPtr`)
- `+0x0C`: Color stream (`colorBufferRelPtr`)
- `+0x10`: Primary TexCoord0 stream (`uv0BufferRelPtr`)
- `+0x14`: Secondary TexCoord1 stream (`uv1BufferRelPtr`)

---

## Decompiled Implementation (Literal from Ghidra)

```c
uint ResShape_InitializeVertexBuffers(int *param_1, undefined4 param_2, undefined4 param_3, int param_4)
{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int local_20;
  
  uVar6 = 0;
  iVar7 = 0;
  iVar4 = *(int *)(*param_1 + 0xc);
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = *param_1 + 0xc + iVar4;
  }
  local_20 = param_4;
  if (iVar4 != 0) {
    iVar4 = *(int *)(*param_1 + 0xc);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *param_1 + 0xc + iVar4;
    }
    iVar5 = *(int *)(iVar4 + 8);
    if (iVar5 == 0) {
      puVar1 = (uint *)0x0;
    }
    else {
      puVar1 = (uint *)(iVar4 + 8 + iVar5);
    }
    if ((puVar1 != (uint *)0x0) && ((*puVar1 & 0x40000000) == 0)) {
      puVar1 = (uint *)0x0;
    }
    uVar2 = FUN_004a676c(puVar1,param_3);
    if (-1 < (int)uVar2) {
      iVar4 = *(int *)(*param_1 + 0xc);
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *param_1 + 0xc + iVar4;
      }
      local_20 = *(int *)(iVar4 + 8);
      if (local_20 == 0) {
        local_20 = 0;
      }
      else {
        local_20 = iVar4 + 8 + local_20;
      }
      uVar6 = FUN_004a5568(&local_20);
    }
    uVar6 = uVar6 | uVar2;
  }
  iVar4 = *(int *)(*param_1 + 0x10);
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = *param_1 + 0x10 + iVar4;
  }
  if (iVar4 != 0) {
    iVar4 = *(int *)(*param_1 + 0x10);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *param_1 + 0x10 + iVar4;
    }
    iVar5 = *(int *)(iVar4 + 8);
    if (iVar5 == 0) {
      puVar1 = (uint *)0x0;
    }
    else {
      puVar1 = (uint *)(iVar4 + 8 + iVar5);
    }
    if ((puVar1 != (uint *)0x0) && ((*puVar1 & 0x40000000) == 0)) {
      puVar1 = (uint *)0x0;
    }
    uVar2 = FUN_004a676c(puVar1,param_3);
    if (-1 < (int)uVar2) {
      iVar4 = *(int *)(*param_1 + 0x10);
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *param_1 + 0x10 + iVar4;
      }
      local_20 = *(int *)(iVar4 + 8);
      if (local_20 == 0) {
        local_20 = 0;
      }
      else {
        local_20 = iVar4 + 8 + local_20;
      }
      uVar3 = FUN_004a5568(&local_20);
      uVar6 = uVar6 | uVar3;
    }
    uVar6 = uVar6 | uVar2;
  }
  iVar4 = *(int *)*param_1;
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = *param_1 + iVar4;
  }
  if (iVar4 != 0) {
    iVar4 = *(int *)*param_1;
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *param_1 + iVar4;
    }
    iVar5 = *(int *)(iVar4 + 8);
    if (iVar5 == 0) {
      puVar1 = (uint *)0x0;
    }
    else {
      puVar1 = (uint *)(iVar4 + 8 + iVar5);
    }
    if ((puVar1 != (uint *)0x0) && ((*puVar1 & 0x40000000) == 0)) {
      puVar1 = (uint *)0x0;
    }
    uVar2 = FUN_004a676c(puVar1,param_3);
    if (-1 < (int)uVar2) {
      iVar4 = *(int *)*param_1;
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *param_1 + iVar4;
      }
      local_20 = *(int *)(iVar4 + 8);
      if (local_20 == 0) {
        local_20 = 0;
      }
      else {
        local_20 = iVar4 + 8 + local_20;
      }
      uVar3 = FUN_004a5568(&local_20);
      uVar6 = uVar6 | uVar3;
    }
    uVar6 = uVar6 | uVar2;
  }
  iVar4 = *(int *)(*param_1 + 4);
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = *param_1 + 4 + iVar4;
  }
  if (iVar4 != 0) {
    iVar4 = *(int *)(*param_1 + 4);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *param_1 + 4 + iVar4;
    }
    iVar5 = *(int *)(iVar4 + 8);
    if (iVar5 == 0) {
      puVar1 = (uint *)0x0;
    }
    else {
      puVar1 = (uint *)(iVar4 + 8 + iVar5);
    }
    if ((puVar1 != (uint *)0x0) && ((*puVar1 & 0x40000000) == 0)) {
      puVar1 = (uint *)0x0;
    }
    uVar2 = FUN_004a676c(puVar1,param_3);
    if (-1 < (int)uVar2) {
      iVar4 = *(int *)(*param_1 + 4);
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *param_1 + 4 + iVar4;
      }
      local_20 = *(int *)(iVar4 + 8);
      if (local_20 == 0) {
        local_20 = 0;
      }
      else {
        local_20 = iVar4 + 8 + local_20;
      }
      uVar3 = FUN_004a5568(&local_20);
      uVar6 = uVar6 | uVar3;
    }
    uVar6 = uVar6 | uVar2;
  }
  iVar4 = *(int *)(*param_1 + 8);
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = *param_1 + 8 + iVar4;
  }
  if (iVar4 != 0) {
    iVar4 = *(int *)(*param_1 + 8);
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *param_1 + 8 + iVar4;
    }
    iVar5 = *(int *)(iVar4 + 8);
    if (iVar5 == 0) {
      puVar1 = (uint *)0x0;
    }
    else {
      puVar1 = (uint *)(iVar4 + 8 + iVar5);
    }
    if ((puVar1 != (uint *)0x0) && ((*puVar1 & 0x40000000) == 0)) {
      puVar1 = (uint *)0x0;
    }
    uVar2 = FUN_004a676c(puVar1,param_3);
    if (-1 < (int)uVar2) {
      iVar4 = *(int *)(*param_1 + 8);
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *param_1 + 8 + iVar4;
      }
      local_20 = *(int *)(iVar4 + 8);
      if (local_20 == 0) {
        local_20 = 0;
      }
      else {
        local_20 = iVar4 + 8 + local_20;
      }
      uVar3 = FUN_004a5568(&local_20);
      uVar6 = uVar6 | uVar3;
    }
    uVar6 = uVar6 | uVar2;
  }
  return uVar6;
}
```
