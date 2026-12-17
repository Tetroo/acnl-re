# `Gfx_ResShape_EmitBoneMatrices` (`0x0048D03C`)

- **Address:** `0x0048D03C` (`0x0048D03C - 0x0048D1BF`)
- **Subsystem:** `Gfx`
- **Status:** `done`

## Summary
Checks `SubMesh` skinning mode (`*(int *)(param_3 + 8) != 2` `[TOOL]`), updates vertex shader skinning flags (`+0x14`), selects the bone matrix table (`+0x1c` vs `+0x24`), and emits PICA200 vertex shader uniform commands (`0x02C0` / `0x02C1`, `0x30` bytes per bone matrix) into the command buffer `DAT_00973a7c`.

## Decompiled Implementation (`[TOOL]` Literal Ghidra Output)

```c
void Gfx_ResShape_EmitBoneMatrices(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int *piVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  
  iVar7 = *(int *)(*(int *)(param_1 + 8) + 8);
  uVar10 = (uint)(*(int *)(param_3 + 8) != 2);
  uVar2 = *(uint *)(*(int *)(*(int *)(param_1 + 8) + 8) + 0x14);
  if (uVar10 == 1) {
    uVar2 = uVar2 & 0xfffffffd;
  }
  else {
    uVar2 = uVar2 | 2;
  }
  *(uint *)(iVar7 + 0x14) = uVar2;
  if (uVar10 == 0) {
    uVar2 = uVar2 & 0xfffffffb;
  }
  else {
    uVar2 = uVar2 | 4;
  }
  *(uint *)(iVar7 + 0x14) = uVar2;
  piVar8 = *(int **)(param_2 + 0x220);
  iVar11 = piVar8[2];
  iVar7 = (**(code **)(*piVar8 + 0x1c))(piVar8);
  iVar3 = (**(code **)(*piVar8 + 0x24))(piVar8);
  iVar9 = 0;
  if (0 < param_4) {
    do {
      puVar1 = DAT_00973a7c;
      iVar5 = *(int *)(iVar11 + 0x1c);
      if (*(int *)(param_3 + 4) == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = param_3 + 4 + *(int *)(param_3 + 4);
      }
      iVar4 = *(int *)(iVar4 + iVar9 * 4);
      if (iVar5 == 0) {
        iVar5 = 0;
      }
      else {
        iVar5 = iVar11 + 0x1c + iVar5;
      }
      iVar6 = 0;
      if (iVar5 != 0) {
        piVar8 = (int *)(iVar5 + iVar4 * 0x10 + 0x28);
        iVar6 = *piVar8;
        if (iVar6 == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = (int)piVar8 + iVar6;
        }
      }
      iVar5 = iVar7;
      if (((*(uint *)(iVar6 + 4) & 0x200) >> 9 & ~uVar10) != 0) {
        iVar5 = iVar3;
      }
      iVar5 = *(int *)(iVar5 + 4);
      if (iVar9 == 0) {
        *DAT_00973a7c = 0x80000019;
        puVar1[1] = 0xf02c0;
        FUN_0014dd20(puVar1 + 2,iVar5 + iVar4 * 0x30,param_4 * 0xc00000 - 0x100000U | 0xf02c1);
        DAT_00973a7c = DAT_00973a7c + 0xf;
      }
      else {
        FUN_0014dce8(DAT_00973a7c);
        DAT_00973a7c = DAT_00973a7c + 0xc;
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < param_4);
  }
  DAT_00973a7c = DAT_00973a7c + 1;
  return;
}
```
