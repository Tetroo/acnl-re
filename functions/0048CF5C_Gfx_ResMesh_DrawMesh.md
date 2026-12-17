# Gfx_ResMesh_DrawMesh (`0x0048CF5C`)

## Overview
Universal draw call for submeshes (`ResMesh`) in the Nintendo `nw::g3d` graphics runtime of Animal Crossing: New Leaf.
Resolves the vertex shape (`ResShapeData`) by indexing `shapeIndex` (`+0x18`) into `ResModelData.shapesRelPtr` (`+0xC8`), binds the corresponding material by indexing `materialIndex` (`+0x1C`) into `modelInstance.materials` (`+0x164`), calls the shape rendering subroutine (`0x0048D20C`), and copies the PICA200 display list commands from `+0x68` (size `+0x6C`).

---

## Metadata
- **Address:** `0x0048CF5C`
- **Subsystem:** `Gfx`
- **Status:** `done`
- **Build Target:** `0004000000198F00` (Welcome amiibo EUR Multi5)
- **ELF Offset:** `0x0039CF5C`

---

## Decompiled Implementation (Ghidra 12.1.3 Literal)

```c
void Gfx_ResMesh_DrawMesh(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = 0;
  piVar1 = (int *)(*(int *)(param_3 + 8) + 200);
  iVar4 = *piVar1;
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = (int)piVar1 + iVar4;
  }
  piVar1 = (int *)(iVar4 + *(int *)(param_2 + 0x18) * 4);
  iVar4 = *piVar1;
  if (iVar4 != 0) {
    iVar2 = iVar4 + (int)piVar1;
  }
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x20) =
       *(undefined4 *)(*(int *)(param_3 + 0x164) + *(int *)(param_2 + 0x1c) * 4);
  FUN_0049483c(*(undefined4 *)(param_1 + 8),0);
  FUN_004954b4(*(undefined4 *)(param_1 + 8),param_2);
  FUN_0048d20c(param_1,param_3,iVar2,*(undefined4 *)(param_2 + 0x28));
  uVar3 = *(uint *)(param_2 + 0x6c);
  FUN_00134568(DAT_00973a7c,*(undefined4 *)(param_2 + 0x68));
  DAT_00973a7c = DAT_00973a7c + (uVar3 & 0xfffffffc);
  return;
}
```

---

## Architectural Analysis & Field Mapping

| Parameter / Variable | Type | Meaning |
|---|---|---|
| `param_1` | `G3dRenderContext*` | Graphics context holding active state and command buffer pointers |
| `param_2` | `ResMeshData*` | Pointer to current submesh descriptor |
| `param_3` | `ModelInstance*` | Runtime instance of the 3D model containing materials and skeleton |
| `*(param_3 + 8)` | `ResModelData*` | Pointer to immutable model definition header |
| `+200` (`+0xC8`) | `int32_t` | Relative offset to shapes pointer table (`shapesRelPtr`) |
| `*(param_2 + 0x18)` | `uint32_t` | `shapeIndex`: index of vertex geometry shape (`ResShapeData`) |
| `*(param_2 + 0x1C)` | `uint32_t` | `materialIndex`: index of material (`ResMaterialData`) |
| `*(param_3 + 0x164)` | `ResMaterialData**` | Array of runtime resolved material objects |
| `*(param_2 + 0x28)` | `uint32_t` | Bone index / skinning node reference for skeletal animation |
| `*(param_2 + 0x68)` | `const void*` | Pointer to pre-compiled PICA200 display list command buffer |
| `*(param_2 + 0x6C)` | `uint32_t` | Byte size of display list command buffer |
| `DAT_00973a7c` | `uint32_t*` | Global PICA200 command packet stream pointer |

---

## Universal Multi-Material Rendering Logic
1. **Shape Resolution:**
   `ResShapeData* shape = *(ResModelData->shapesRelPtr + mesh->shapeIndex * 4)`.
2. **Material Binding:**
   `context->activeMaterial = modelInstance->materials[mesh->materialIndex]`.
   Ensures that models with distinct materials across submeshes (e.g. house walls vs roof, station facade vs platform interior, tree trunks vs foliage) bind the appropriate textures and PICA200 TexEnv parameters prior to vertex processing.
3. **Shape Draw:**
   `FUN_0048d20c(context, modelInstance, shape, mesh->skinningNodeIndex)` configures vertex buffer attributes (positions, normals, UVs, colors) and issues the draw command.
4. **Display List Flush:**
   Copies raw display list commands directly into the GPU command buffer (`DAT_00973a7c`).
