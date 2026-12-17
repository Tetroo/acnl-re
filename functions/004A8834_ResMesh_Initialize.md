# Function: ResMesh_Initialize (0x004A8834)

## 1. Metadata
- **Address:** `0x004A8834`
- **Subsystem:** `Gfx`
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`ResMesh_Initialize` is the core mesh-binding function of the Nintendo `nw::g3d` / CGFX engine in *Animal Crossing: New Leaf*. In CGFX `CMDL` models, geometry is split into independent `Shape` objects (containing vertex streams and index buffers) and `Material` objects (containing texture samplers, shader parameters, and TevStage color registers).

`ResMesh_Initialize` binds a specific `Shape` to its corresponding `Material`:
1. **Shape Index Resolution (`+0x18`):** Queries `*(int *)(*param_1 + 0x18)` from `ResMeshData` to index into the model's shapes array at `modelBase + 0xC8`.
2. **Material Index Resolution (`+0x1C`):** Queries `*(int *)(*param_1 + 0x1C)` from `ResMeshData` to index into the model's material dictionary at `modelBase + 0xC0`.
3. **Display List Generation:** Allocates display list command buffers via `FUN_004b11bc` and `FUN_004b1230`, writing GPU command buffers to `+0x60`, `+0x64`, `+0x68`, and `+0x6C`.

---

## 3. Byte-Exact Offsets & Structure Layout `[TOOL]`

| Structure | Offset | Field | Description |
|---|---|---|---|
| `ResMeshData` | `+0x18` | `shapeIndex` | `uint32_t`: Index of target `ResShapeData` in model shapes list (`model + 0xC8`) |
| `ResMeshData` | `+0x1C` | `materialIndex` | `uint32_t`: Index of target `ResMaterialData` in model material dictionary (`model + 0xC0`) |
| `ResMeshData` | `+0x60` | `displayListPtr` | `uint32_t`: Pointer / offset to primary GPU PICA200 command buffer |
| `ResMeshData` | `+0x64` | `displayListSize` | `uint32_t`: Byte size of primary display list |
| `ResMeshData` | `+0x68` | `secondListPtr` | `uint32_t`: Pointer / offset to secondary display list |
| `ResMeshData` | `+0x6C` | `secondListSize` | `uint32_t`: Byte size of secondary display list |
| `ResModelData` | `+0xB4` | `meshCount` | `uint32_t`: Count of `ResMesh` binding nodes |
| `ResModelData` | `+0xB8` | `meshListRelPtr` | `int32_t`: Relative pointer to `ResMesh` pointer array |
| `ResModelData` | `+0xBC` | `materialCount` | `uint32_t`: Count of materials |
| `ResModelData` | `+0xC0` | `materialsRelPtr` | `int32_t`: Relative pointer to materials dictionary |
| `ResModelData` | `+0xC4` | `shapeCount` | `uint32_t`: Count of shapes |
| `ResModelData` | `+0xC8` | `shapesRelPtr` | `int32_t`: Relative pointer to shapes list |

---

## 4. Decompiled Implementation `[TOOL]`
```c
void ResMesh_Initialize(int *param_1, int param_2, int *param_3)
{
  char cVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int unaff_r10;
  int iVar9;
  uint uVar10;
  int local_38;
  int local_34;
  int local_30;
  int iStack_2c;
  int local_28;
  
  if (*(int *)(param_2 + 200) == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = param_2 + 200 + *(int *)(param_2 + 200);
  }
  piVar3 = (int *)(iVar2 + *(int *)(*param_1 + 0x18) * 4);
  iVar2 = *piVar3;
  if (iVar2 != 0) {
    unaff_r10 = iVar2 + (int)piVar3;
  }
  if (iVar2 == 0) {
    unaff_r10 = 0;
  }
  iVar2 = *(int *)(param_2 + 0xc0);
  if (iVar2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = iVar2 + param_2 + 0xc0;
  }
  if (iVar2 == 0) {
    iVar2 = 0;
  }
  else {
    piVar3 = (int *)(iVar2 + *(int *)(*param_1 + 0x1c) * 0x10 + 0x28);
    iVar2 = *piVar3;
    if (iVar2 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = iVar2 + (int)piVar3;
    }
  }
  if (*(int *)(iVar2 + 0x284) == 0) {
    local_28 = 0;
  }
  else {
    local_28 = iVar2 + 0x284 + *(int *)(iVar2 + 0x284);
  }
  iVar4 = ResMaterial_ResolveMaterialObject(&local_28);
  iVar7 = *(int *)(iVar4 + 0x2c);
  if (iVar7 == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = iVar4 + 0x2c + iVar7;
  }
  piVar3 = (int *)(iVar7 + *(int *)(iVar2 + 0x28c) * 4);
  iVar2 = *piVar3;
  if (iVar2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = iVar2 + (int)piVar3;
  }
  iVar4 = FUN_004b11bc(unaff_r10,iVar2);
  iVar7 = FUN_004b1230(unaff_r10,iVar2);
  iVar8 = iVar4 + iVar7;
  iVar5 = (**(code **)(*param_3 + 8))(param_3,iVar8,4);
  local_34 = iVar5 + iVar8;
  local_38 = iVar5;
  local_30 = iVar5;
  iStack_2c = iVar8;
  FUN_007e4e88(&local_38,unaff_r10,iVar2);
  FUN_004b0fb0(&local_38,unaff_r10,iVar2);
  iVar8 = -1;
  *(int *)(*param_1 + 0x60) = iVar5;
  *(int *)(*param_1 + 100) = iVar4;
  *(int *)(*param_1 + 0x68) = *(int *)(*param_1 + 0x60) + iVar4;
  iVar4 = 0;
  *(int *)(*param_1 + 0x6c) = iVar7;
  *(int **)(*param_1 + 0x80) = param_3;
  iVar7 = *param_1;
  *(uint *)(iVar7 + 0x2c) = *(uint *)(iVar7 + 0x2c) & 0xfffffffc;
  *(undefined4 *)(iVar7 + 0x38) = 0;
  *(undefined4 *)(iVar7 + 0x40) = 0;
  *(undefined4 *)(iVar7 + 0x44) = 0;
  *(undefined4 *)(iVar7 + 0x48) = 0;
  return;
}
```
