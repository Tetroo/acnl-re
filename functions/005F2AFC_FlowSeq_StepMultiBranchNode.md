# `FlowSeq_StepMultiBranchNode` (0x005F2AFC)

## 1. Overview
- **Subsystem:** Script / Dialogue Flowchart Engine (MSBF / FLW3)
- **Role:** Evaluates multi-way choice branch nodes (Type 3) in dialogue flows (e.g. 2, 3, or 4 options menu during Rover's train questions).
- **Address:** `0x005F2AFC`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Flowchart interpreter context.
- `param_2` (`undefined4`): Node reference parameter.
- `param_3` (`undefined4`): Multi-branch node descriptor.
- **Return Value:** `undefined1*`: Stack scratch buffer pointer.

## 3. Algorithm & Branch Resolution
1. Fetches number of choices `uVar2 = FUN_007549b8(auStack_20)`.
2. Queries choice resolution handler via virtual callback at vtable slot 3 (`*(code**)(*piVar3 + 0x0C)`).
   Passes selected choice index buffer `local_28[0]`.
3. Validates selected choice `local_28[0] < uVar2`.
4. Resolves destination node ID from 16-bit choice table array:
   - Fetches choice table base pointer: `iVar4 = FUN_00159510(param_2, *(undefined4*)(param_1 + 0x0C))`.
   - Reads 16-bit target node ID: `uVar2 = (uint)*(ushort*)(iVar4 + local_28[0] * 2)`.
   - If `uVar2 != 0xFFFF`, destination is valid: `uVar5 = uVar2`.
5. Updates next node ID in interpreter context:
   `*(uint*)(param_1 + 0x10) = uVar5`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 * FlowSeq_StepMultiBranchNode(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  uint local_28 [2];
  undefined1 auStack_20 [12];
  
  FUN_005b0760(auStack_20,param_3);
  uVar2 = FUN_007549b8(auStack_20);
  uVar5 = 0xffffffff;
  if ((uVar2 != 0) && (piVar3 = *(int **)(*(int *)(param_1 + 0x20) + 0x1c), piVar3 != (int *)0x0)) {
    local_28[0] = uVar2;
    iVar4 = (**(code **)(*piVar3 + 0xc))(piVar3,local_28,auStack_20);
    if (iVar4 == 2) {
      uVar1 = 1;
    }
    else {
      if (uVar2 <= local_28[0]) {
        local_28[0] = 0;
      }
      uVar1 = 0;
    }
    *(undefined1 *)(param_1 + 0x1e5) = uVar1;
    if (((local_28[0] < uVar2) &&
        (iVar4 = FUN_00159510(param_2,*(undefined4 *)(param_1 + 0xc)), iVar4 != 0)) &&
       (uVar2 = (uint)*(ushort *)(iVar4 + local_28[0] * 2), uVar2 != 0xffff)) {
      uVar5 = uVar2;
    }
  }
  if (*(char *)(param_1 + 0x1e5) == '\0') {
    if (*(int *)(param_1 + 0x1e0) < 0) {
      if ((int)uVar5 < 0) {
        *(undefined1 *)(param_1 + 0x1c) = 1;
      }
      else {
        *(uint *)(param_1 + 0x10) = uVar5;
      }
    }
    else {
      *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x1e0);
      *(undefined4 *)(param_1 + 0x1e0) = 0xffffffff;
    }
  }
  return auStack_20;
}
```
