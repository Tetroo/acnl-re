# `Audio_Bgm_SwitchStageBgm` (0x005832F8)

## 1. Overview
- **Subsystem:** Audio / Stage BGM Manager (`StageOpusMgr`)
- **Role:** Handles transition and playback switching of the background music stream upon entering new rooms, outdoor acres, or special event scenes. Stops existing music, resolves target BGM ID, dispatches factory constructor from table `DAT_008445bc`, and begins stream decoding.
- **Address:** `0x005832F8`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base pointer to `StageOpusMgr` singleton instance.
- `param_2` (`undefined4`): Destination scene/stage identifier.
- **Return Value:** `void`.

## 3. Algorithm & Vtable Execution
1. Stop current BGM stream:
   - Queries current controller pointer at `*(param_1 + 8)`.
   - If active, invokes Stop callback at vtable slot 6 (`*(code**)(*piVar1 + 0x18)`).
   - Resets state byte `*(char*)(param_1 + 0xC) = 0x39`.
2. Resolve new BGM ID:
   - Dispatches `iVar2 = Audio_Bgm_ResolveStageId(param_1, param_2)`.
   - Stores target ID into `*(char*)(param_1 + 0xC)`.
3. Construct BGM controller:
   - Indexes factory table `DAT_008445bc + iVar2 * 8`.
   - Dispatches constructor `(*pcVar3)(piVar1)`.
   - Stores new controller instance into `*(param_1 + 8)`.
4. Start playback:
   - Invokes Play callback at vtable slot 8 (`*(code**)(*piVar1 + 0x20)`).
   - Sets playing flag: `*(char*)(controller + 0x1B) = 1`.
   - Binds target scene track at vtable slot 12 (`*(code**)(*controller + 0x30)`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Audio_Bgm_SwitchStageBgm(int param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  
  piVar1 = *(int **)(param_1 + 8);
  if ((*(ushort *)(param_1 + 0xe) & 1) == 0) {
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x18))();
      *(undefined4 *)(param_1 + 8) = 0;
      *(undefined1 *)(param_1 + 0xc) = 0x39;
    }
    iVar2 = Audio_Bgm_ResolveStageId(param_1,param_2);
    *(char *)(param_1 + 0xc) = (char)iVar2;
    piVar1 = (int *)(param_1 + ((int)*(uint *)(&DAT_008445c0 + iVar2 * 8) >> 1));
    if ((*(uint *)(&DAT_008445c0 + iVar2 * 8) & 1) == 0) {
      pcVar3 = *(code **)(&DAT_008445bc + iVar2 * 8);
    }
    else {
      pcVar3 = *(code **)(*piVar1 + *(int *)(&DAT_008445bc + iVar2 * 8));
    }
    piVar1 = (int *)(*pcVar3)(piVar1);
    *(int **)(param_1 + 8) = piVar1;
    (**(code **)(*piVar1 + 0x20))();
    *(undefined1 *)(*(int *)(param_1 + 8) + 0x1b) = 1;
    (**(code **)(**(int **)(param_1 + 8) + 0x30))(*(int **)(param_1 + 8),param_2);
  }
  else if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x34))(piVar1,param_2);
  }
  if ((DAT_0094d4a7 == '\0') && (iVar2 = FUN_005829a4(param_2), iVar2 != 0)) {
    FUN_00588e00(&DAT_0094d4a4,1,0);
  }
  *(ushort *)(param_1 + 0xe) = *(ushort *)(param_1 + 0xe) & 0xff3f;
  return;
}
```
