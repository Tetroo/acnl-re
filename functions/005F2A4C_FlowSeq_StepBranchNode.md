# `FlowSeq_StepBranchNode` (0x005F2A4C)

## 1. Overview
- **Subsystem:** Script / Dialogue Flowchart Engine (MSBF / FLW3)
- **Role:** Evaluates binary conditional branch nodes (Type 2) in dialogue flows (e.g. asking a Yes/No question or checking player status).
- **Address:** `0x005F2A4C`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Flowchart interpreter context.
- `param_2` (`undefined4`): Node reference parameter.
- `param_3` (`undefined4`): Branch condition argument descriptor.
- **Return Value:** `undefined1*`: Stack scratch buffer pointer.

## 3. Algorithm
1. Extracts virtual evaluation handler from flow sequence context at `*(int**)(*(int*)(param_1 + 0x20) + 0x1C)`.
2. Dispatches evaluator callback at vtable slot 4 (`*(code**)(*piVar1 + 0x10)`).
3. If callback result is `2` (asynchronous/pending), sets pending flag `*(bool*)(param_1 + 0x1E5) = true`.
4. If not pending (`*(char*)(param_1 + 0x1E5) == 0`):
   - If override next node `param_1[0x1E0] < 0`:
     - Evaluates true/false target node via `FUN_007549ac(auStack_18)` and sets `*(undefined4*)(param_1 + 0x10) = uVar3` (next node ID).
   - Else uses explicit override next node `*(param_1 + 0x1E0)` and resets override to `-1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 * FlowSeq_StepBranchNode(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 auStack_18 [12];
  
  FUN_005b0734(auStack_18,param_3);
  piVar1 = *(int **)(*(int *)(param_1 + 0x20) + 0x1c);
  if (piVar1 != (int *)0x0) {
    iVar2 = (**(code **)(*piVar1 + 0x10))(piVar1,param_2,auStack_18);
    *(bool *)(param_1 + 0x1e5) = iVar2 == 2;
  }
  if (*(char *)(param_1 + 0x1e5) == '\0') {
    if (*(int *)(param_1 + 0x1e0) < 0) {
      iVar2 = FUN_00754990(auStack_18);
      if (iVar2 == 0) {
        *(undefined1 *)(param_1 + 0x1c) = 1;
      }
      else {
        uVar3 = FUN_007549ac(auStack_18);
        *(undefined4 *)(param_1 + 0x10) = uVar3;
      }
    }
    else {
      *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x1e0);
      *(undefined4 *)(param_1 + 0x1e0) = 0xffffffff;
    }
  }
  return auStack_18;
}
```
