# Flora_BsFgProc_RenderMultiMesh (`0x0058F6B0`)

## Overview
Foreground object rendering loop responsible for rendering all multi-mesh flora, outdoor trees, and bushes in Animal Crossing: New Leaf.
Iterates over the `ResMesh` table of a model instance, calculating the relative offsets to each submesh, and dispatches individual draw calls to `Gfx_ResMesh_DrawMesh` (`0x0048CF5C`).

---

## Metadata
- **Address:** `0x0058F6B0`
- **Subsystem:** `Town`
- **Status:** `done`
- **Build Target:** `0004000000198F00` (Welcome amiibo EUR Multi5)
- **ELF Offset:** `0x0049F6B0`

---

## Decompiled Implementation (Ghidra 12.1.3 Literal)

```c
void Flora_BsFgProc_RenderMultiMesh(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  
  iVar5 = *(int *)(param_1 + 0x108);
  FUN_0058f5bc(param_1,param_3);
  DAT_0094de84 = 0xffffffff;
  DAT_0094de88 = 0xffffffff;
  DAT_0094de8c = 0;
  FUN_004ef624(0x1fff);
  piVar3 = *(int **)(iVar5 + 0x170);
  if (piVar3 == *(int **)(iVar5 + 0x174)) {
    piVar3 = (int *)(*(int *)(iVar5 + 8) + 0xb8);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      piVar3 = (int *)0x0;
    }
    else {
      piVar3 = (int *)(iVar2 + (int)piVar3);
    }
  }
  piVar4 = *(int **)(iVar5 + 0x174);
  if (*(int **)(iVar5 + 0x170) == piVar4) {
    iVar2 = *(int *)(iVar5 + 8);
    if (*(int *)(iVar2 + 0xb8) == 0) {
      iVar1 = 0;
    }
    else {
      iVar1 = iVar2 + 0xb8 + *(int *)(iVar2 + 0xb8);
    }
    piVar4 = (int *)(iVar1 + *(int *)(iVar2 + 0xb4) * 4);
  }
  for (; piVar3 != piVar4; piVar3 = piVar3 + 1) {
    if (*piVar3 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = *piVar3 + (int)piVar3;
    }
    Gfx_ResMesh_DrawMesh(param_2,iVar2,iVar5);
  }
  return;
}
```

---

## Technical Details

### 1. Structure Offsets
- `param_1 + 0x108`: Model instance pointer (`ModelInstance*`).
- `iVar5 + 8`: Pointer to `ResModelData` (immutable model header).
- `ResModelData + 0xB4`: `meshCount` (number of submeshes).
- `ResModelData + 0xB8`: `meshListRelPtr` (relative pointer to array of relative submesh offsets).
- `iVar5 + 0x170` / `0x174`: Mesh range start and end iterators.

### 2. Multi-Submesh Iteration
Iterates from `piVar3` to `piVar4` (`piVar3 != piVar4; piVar3++`):
1. Resolves relative pointer: `ResMeshData* mesh = *piVar3 + (int)piVar3`.
2. Dispatches draw call: `Gfx_ResMesh_DrawMesh(renderContext, mesh, modelInstance)`.

This ensures that compound outdoor objects (such as trees consisting of trunk meshes, foliage clusters, and fruit branches, or bushes with flower buds) are rendered with correct materials and textures per submesh.
