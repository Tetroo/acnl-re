# `FlowSeq_ExecuteMessageNode` (0x005F2614)

## 1. Overview
- **Subsystem:** Script / Dialogue Flowchart Engine (MSBF / FLW3)
- **Role:** Executes a Type 1 dialogue message node from `NPC_Rover_Train.msbf` (or any other conversation flow). Unpacks text resource index, binds string to UI text component, and transitions dialogue state machine.
- **Address:** `0x005F2614`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined4*`): Pointer to active flow node execution context structure.
- **Return Value:** `void`.

## 3. Algorithm & Dialogue Lifecycle
1. Inspects dialog control flags at `*(char*)(*(int*)(param_1[1] + 4) + 4)`:
   - `0`: Standard dialogue message.
   - `7`: Modal response text.
   - `8`: Choice prompt text.
2. Invokes virtual method at slot 8 of text display controller `*(int*)*param_1 + 0x20` to prepare window.
3. Resets dialogue window cursor and completion flags (`*(param_1[1] + 0x48) = -1`).
4. Binds label string descriptor `local_60 = &DAT_00903678` into dialogue buffer via `FUN_0013cd24`.
5. Sets dialogue state machine state to `3`:
   `*(undefined1*)(param_1 + 2) = 3` (State 3 = Waiting for text typewriter display to finish and player input button press).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void FlowSeq_ExecuteMessageNode(undefined4 *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined **ppuVar5;
  int iVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  int local_68 [2];
  undefined *local_60;
  undefined4 local_5c;
  undefined1 auStack_40 [36];
  
  iVar6 = *(int *)(param_1[1] + 4);
  cVar1 = *(char *)(iVar6 + 4);
  bVar7 = cVar1 == '\0';
  bVar8 = cVar1 == '\a';
  bVar9 = cVar1 == '\b';
  if (bVar9) {
    cVar1 = *(char *)(iVar6 + 6);
  }
  if (bVar9 && cVar1 == '\x05' || (bVar7 || bVar8)) {
    (**(code **)(*(int *)*param_1 + 0x20))((int *)*param_1,param_1 + 0xb);
    iVar2 = param_1[1];
    **(undefined1 **)(iVar2 + 0xc) = 0;
    **(undefined1 **)(iVar2 + 0x38) = 0;
    *(undefined4 *)(iVar2 + 0x48) = 0xffffffff;
    iVar2 = param_1[1];
    (**(code **)(param_1[0xb] + 8))(param_1 + 0xb);
    local_5c = param_1[0xc];
    local_60 = &DAT_00903678;
    FUN_0013cd24(iVar2 + 8,&local_60,0xffffffff);
    iVar2 = param_1[4];
    if (iVar2 < 1) {
      if (*(char *)param_1[6] == '\0') {
        *(undefined4 *)(param_1[1] + 0x48) = param_1[3];
      }
      else {
        iVar2 = param_1[1];
        (**(code **)(param_1[5] + 8))(param_1 + 5);
        local_5c = param_1[6];
        local_60 = &DAT_00903678;
        FUN_0013cd24(iVar2 + 0x34,&local_60,0xffffffff);
      }
    }
    else {
      uVar3 = FUN_0054969c(auStack_40,param_1[1] + 0x34);
      iVar4 = FUN_00544044(uVar3,&DAT_00893a08);
      local_68[0] = iVar2;
      iVar2 = FUN_00543a78(iVar4,&local_60);
      if (iVar2 != 0) {
        if ((char)local_60 == '\0') {
          ppuVar5 = (undefined **)0x0;
        }
        else {
          ppuVar5 = &local_60;
        }
        FUN_00543d60(local_68,ppuVar5,*(undefined4 *)(iVar4 + 4));
      }
      FUN_00543f70(iVar4);
    }
    *(undefined1 *)(iVar6 + 0x20) = 0;
    *(undefined1 *)(iVar6 + 5) = 1;
    if (*(char *)(iVar6 + 4) == '\b') {
      FUN_005fac68(*(undefined4 *)(iVar6 + 0x348));
    }
    *(undefined1 *)(param_1 + 2) = 3;
  }
  return;
}
```
