# `HumanAnim_BindBankAnimations` (0x006E4228)

## 1. Overview
- **Subsystem:** Actor / Human Character Animation
- **Role:** Binds skeletal animation tracks (`SKLA`) and facial expression blend channels from the loaded `.bcres` container dictionary into the runtime animation table for bank `param_2`.
- **Address:** `0x006E4228`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Pointer to `HumanAnimManager` instance.
- `param_2` (`uint`): Bank index (`0 <= param_2 < 14`).

## 3. Algorithm & Behavior
1. Validates `param_2 < 0xE`.
2. Checks bank loaded bit: `*(byte *)(param_1 + 0x35e0 + (param_2 >> 3)) & (1 << (param_2 & 7))`.
3. Loops through all `0x276` (630) animation entries:
   - Queries bank assignment from `AnimParam.bin` entry: `*(byte *)(puVar4 + 0xF) >> 4`.
   - If entry belongs to current bank:
     - Extracts animation name from table `DAT_00864b8c[uVar9 * 4]`.
     - Fallback if name is null: `"nml_wait1"` (Normal Idle).
     - Resolves `SKLA` track pointer from CGFX dictionary offset `+0x68` using `FUN_00735a34`.
     - Stores base skeletal body track at `*(int *)(iVar8 + 0xe80)`.
     - Stores facial blend track 1 at `*(int *)(iVar8 + 0xe84)`.
     - Stores facial blend track 2 at `*(int *)(iVar8 + 0xe88)`.
     - Stores facial blend track 3 at `*(int *)(iVar8 + 0xe8c)`.
4. Marks bank loaded bit in bitfield `+0x35e0`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void HumanAnim_BindBankAnimations(int param_1,uint param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  char *pcVar11;
  bool bVar12;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  undefined1 *local_38;
  int local_34;
  uint local_30;
  int local_2c;
  
  if (0xd < param_2) {
    return;
  }
  local_34 = param_1 + 0x35e0;
  local_30 = param_2 & 7;
  if ((*(byte *)(local_34 + (param_2 >> 3)) >> local_30 & 1) == 0) {
    uVar9 = 0;
    do {
      if (DAT_00a149d0 == (undefined4 *)0x0) {
        puVar4 = &DAT_00a13b48;
      }
      else {
        puVar4 = DAT_00a149d0;
        if (((uVar9 & 0xffff) < 0x276) &&
           (puVar6 = (undefined4 *)((int)DAT_00a149d0 + (uVar9 & 0xffff) * 0x12),
           puVar6 != (undefined4 *)0x0)) {
          puVar4 = puVar6;
        }
      }
      uVar1 = (uint)(*(byte *)((int)puVar4 + 0xf) >> 4);
      if (0xd < uVar1) {
        uVar1 = 0;
      }
      if (param_2 == uVar1) {
        iVar8 = param_1 + uVar9 * 0x10;
        local_2c = param_1 + uVar1 * 0x108;
        pcVar11 = (char *)(&DAT_00864b8c)[uVar9 * 4];
        iVar10 = *(int *)(local_2c + 8);
        bVar12 = pcVar11 == (char *)0x0;
        if (bVar12) {
          iVar10 = *(int *)(param_1 + 8);
          pcVar11 = "nml_wait1";
        }
        if (*(int *)(iVar10 + 0x68) == 0) {
          local_48 = 0;
        }
        else {
          local_48 = iVar10 + 0x68 + *(int *)(iVar10 + 0x68);
        }
        local_38 = (undefined1 *)&local_48;
        if (local_48 != 0 && pcVar11 != (char *)0x0) {
          uVar2 = FUN_002faa60(pcVar11);
          iVar3 = FUN_00735a34(local_38,pcVar11,uVar2);
          if (iVar3 != 0 && *(int *)(iVar3 + 0xc) != 0) {
            *(int *)(iVar8 + 0xe80) = iVar3 + 0xc + *(int *)(iVar3 + 0xc);
          }
        }
      }
      uVar9 = uVar9 + 1;
    } while (uVar9 < 0x276);
    pbVar5 = (byte *)(local_34 + (param_2 >> 3));
    *pbVar5 = *pbVar5 | (byte)(1 << (local_30 & 0xff));
  }
  return;
}
```
