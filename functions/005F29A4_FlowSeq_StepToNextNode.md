# `FlowSeq_StepToNextNode` (0x005F29A4)

## 1. Overview
- **Subsystem:** Script / Dialogue Flowchart Engine (MSBF / FLW3)
- **Role:** Advances sequential flowchart execution to the next node index, or marks the flow sequence as completed when the end of a dialogue chain is reached.
- **Address:** `0x005F29A4`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Flowchart interpreter context.
- `param_2` (`undefined4`): Context reference parameter.
- `param_3` (`undefined4`): Node step descriptor.
- **Return Value:** `undefined1*`: Stack scratch buffer pointer.

## 3. Algorithm
1. Queries flow sequence controller at `*(int**)(*(int*)(param_1 + 0x20) + 0x1C)`.
2. Invokes step callback at vtable slot 5 (`*(code**)(*piVar1 + 0x14)`).
3. If callback returns `2` (asynchronous/busy), sets `*(bool*)(param_1 + 0x1E5) = true`.
4. If not busy:
   - If override next node `*(int*)(param_1 + 0x1E0) < 0`:
     - Checks if another node follows via `FUN_0075495c(auStack_10)`.
     - If `0` (terminal node): sets completion flag `*(undefined1*)(param_1 + 0x1C) = 1`.
     - Else fetches next node index via `FUN_00754978(auStack_10)` and updates `*(undefined4*)(param_1 + 0x10) = uVar3`.
   - Else sets `*(int*)(param_1 + 0x10) = *(int*)(param_1 + 0x1E0)` and clears override to `-1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 * FlowSeq_StepToNextNode(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 auStack_10 [8];
  
  FUN_005b0708(auStack_10,param_3);
  piVar1 = *(int **)(*(int *)(param_1 + 0x20) + 0x1c);
  if (piVar1 != (int *)0x0) {
    iVar2 = (**(code **)(*piVar1 + 0x14))(piVar1,auStack_10);
    *(bool *)(param_1 + 0x1e5) = iVar2 == 2;
  }
  if (*(char *)(param_1 + 0x1e5) == '\0') {
    if (*(int *)(param_1 + 0x1e0) < 0) {
      iVar2 = FUN_0075495c(auStack_10);
      if (iVar2 == 0) {
        *(undefined1 *)(param_1 + 0x1c) = 1;
      }
      else {
        uVar3 = FUN_00754978(auStack_10);
        *(undefined4 *)(param_1 + 0x10) = uVar3;
      }
    }
    else {
      *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x1e0);
      *(undefined4 *)(param_1 + 0x1e0) = 0xffffffff;
    }
  }
  return auStack_10;
}
```
