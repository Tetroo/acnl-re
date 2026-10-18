# `Animation_EvaluateSkeletalTrack` (0x004D4220)

## 1. Overview
- **Subsystem:** Gfx / Skeletal Animation
- **Role:** Evaluates and relocates Nintendo CGFX Skeletal Animation (`SKLA`) tracks, unpacking bone transform channels (Scale, Rotate/Quaternion, Translate) and Hermite spline animation curves.
- **Address:** `0x004D4220`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`int*`): Pointer to runtime memory allocator.
- `param_2` (`int*`): Pointer to raw binary `SKLA` animation data chunk from `.bcres`.
- **Return Value:** Pointer to instantiated and relocated skeletal track evaluator struct.

## 3. Data Structures & Keyframe Evaluation
- Allocates runtime evaluator header of `0x28` (40 bytes).
- Unpacks `iVar7` bone animation tracks (`param_2 + 0x18`).
- For type 7 tracks (`*(int *)(iVar10 + 8) == 7`, bone transform tracks):
  - `uVar19`: Number of animated sub-channels.
  - Stride per animated channel: `0x20` (32 bytes).
  - Channels contain:
    - `puVar11[0..2]`: Initial/constant values (Scale, Rotation/Euler/Quaternion, Translation).
    - `puVar11[4]`: Spline interpolation flags (Hermite vs Step vs Linear).
    - `puVar11[5]`: Frame key timestamp array offset.
    - `puVar11[6]`: Keyframe value and tangent slope array offset.
- Evaluator tracking header: 24 bytes (`0x18`) storing duration, loop flags, and sample rates.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 * Animation_EvaluateSkeletalTrack(int *param_1,int *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  uint *puVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  uint *puVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  undefined4 *puVar16;
  uint *puVar17;
  int iVar18;
  uint uVar19;
  bool bVar20;
  
  puVar1 = (undefined4 *)(**(code **)(*param_1 + 8))(param_1,0x28,4);
  puVar1[1] = *(undefined4 *)(*param_2 + 4);
  *puVar1 = *(undefined4 *)*param_2;
  piVar6 = (int *)(*param_2 + 8);
  bVar20 = *piVar6 == 0;
  if (!bVar20) {
    piVar6 = (int *)((int)piVar6 + *piVar6);
    bVar20 = piVar6 == (int *)0x0;
  }
  if (bVar20) {
    iVar7 = 0;
  }
  else {
    iVar7 = (int)piVar6 - (int)(puVar1 + 2);
  }
  puVar1[2] = iVar7;
  piVar6 = (int *)(*param_2 + 0xc);
  bVar20 = *piVar6 == 0;
  if (!bVar20) {
    piVar6 = (int *)((int)piVar6 + *piVar6);
    bVar20 = piVar6 == (int *)0x0;
  }
  if (bVar20) {
    iVar7 = 0;
  }
  else {
    iVar7 = (int)piVar6 - (int)(puVar1 + 3);
  }
  puVar1[3] = iVar7;
  *(undefined1 *)(puVar1 + 4) = *(undefined1 *)(*param_2 + 0x10);
  puVar1[5] = *(undefined4 *)(*param_2 + 0x14);
  puVar1[6] = *(undefined4 *)(*param_2 + 0x18);
  puVar1[8] = *(undefined4 *)(*param_2 + 0x20);
  piVar6 = (int *)(*param_2 + 0x24);
  bVar20 = *piVar6 == 0;
  if (!bVar20) {
    piVar6 = (int *)((int)piVar6 + *piVar6);
    bVar20 = piVar6 == (int *)0x0;
  }
  if (bVar20) {
    iVar7 = 0;
  }
  else {
    iVar7 = (int)piVar6 - (int)(puVar1 + 9);
  }
  puVar1[9] = iVar7;
  iVar7 = *(int *)(*param_2 + 0x18);
  iVar18 = iVar7 * 0x10 + 0x1c;
  iVar2 = (**(code **)(*param_1 + 8))(param_1,iVar18,4);
  iVar8 = *(int *)(*param_2 + 0x1c);
  if (iVar8 != 0) {
    iVar8 = iVar8 + *param_2 + 0x1c;
  }
  FUN_002f8510(iVar2,iVar8,iVar18);
  iVar18 = 0;
  iVar8 = *(int *)(*param_2 + 0x1c);
  if (iVar8 == 0) {
    iVar8 = 0;
  }
  else {
    iVar8 = *param_2 + 0x1c + iVar8;
  }
  if (0 < iVar7) {
    do {
      iVar9 = iVar2 + (iVar18 + 1) * 0x10;
      iVar10 = iVar8 + (iVar18 + 1) * 0x10;
      iVar3 = iVar10 + 0x14;
      bVar20 = *(int *)(iVar10 + 0x14) == 0;
      if (!bVar20) {
        iVar3 = iVar3 + *(int *)(iVar10 + 0x14);
        bVar20 = iVar3 == 0;
      }
      if (bVar20) {
        iVar3 = 0;
      }
      else {
        iVar3 = iVar3 - (iVar9 + 0x14);
      }
      *(int *)(iVar9 + 0x14) = iVar3;
      piVar6 = (int *)(iVar10 + 0x18);
      bVar20 = *piVar6 == 0;
      if (!bVar20) {
        piVar6 = (int *)((int)piVar6 + *piVar6);
        bVar20 = piVar6 == (int *)0x0;
      }
      if (bVar20) {
        iVar3 = 0;
      }
      else {
        iVar3 = (int)piVar6 - (iVar9 + 0x18);
      }
      *(int *)(iVar9 + 0x18) = iVar3;
      iVar3 = *(int *)(*param_2 + 0x1c);
      if (iVar3 == 0) {
        iVar3 = 0;
      }
      else {
        iVar3 = *param_2 + 0x1c + iVar3;
      }
      iVar10 = 0;
      if (iVar3 != 0) {
        piVar6 = (int *)(iVar3 + iVar18 * 0x10 + 0x28);
        iVar10 = *piVar6;
        if (iVar10 == 0) {
          iVar10 = 0;
        }
        else {
          iVar10 = (int)piVar6 + iVar10;
        }
      }
      if (*(int *)(iVar10 + 8) == 7) {
        iVar3 = *(int *)(*param_2 + 0x1c);
        if (iVar3 == 0) {
          iVar3 = 0;
        }
        else {
          iVar3 = *param_2 + 0x1c + iVar3;
        }
        if (iVar3 == 0) {
LAB_004d4458:
          puVar17 = (uint *)0x0;
        }
        else {
          piVar6 = (int *)(iVar3 + iVar18 * 0x10 + 0x28);
          iVar3 = *piVar6;
          if (iVar3 == 0) goto LAB_004d4458;
          puVar17 = (uint *)(iVar3 + (int)piVar6);
        }
        uVar19 = puVar17[4];
        iVar3 = (**(code **)(*param_1 + 8))(param_1,uVar19 << 2,4);
        iVar10 = (**(code **)(*param_1 + 8))(param_1,uVar19 << 5,4);
        iVar14 = 0;
        if (0 < (int)uVar19) {
          do {
            puVar11 = (undefined4 *)(iVar10 + iVar14 * 0x20);
            puVar16 = (undefined4 *)0x0;
            if (puVar17[5] != 0) {
              puVar16 = (undefined4 *)((int)puVar17 + puVar17[5] + 0x14);
            }
            iVar15 = puVar16[iVar14];
            puVar4 = (undefined4 *)0x0;
            if (iVar15 != 0) {
              puVar4 = (undefined4 *)((int)(puVar16 + iVar14) + iVar15);
            }
            *puVar11 = *puVar4;
            puVar11[1] = puVar4[1];
            puVar11[2] = puVar4[2];
            if (puVar4[3] == 0) {
              iVar15 = 0;
            }
            else {
              iVar15 = (int)puVar4 + puVar4[3] + 0xc;
            }
            piVar6 = puVar11 + 3;
            if (iVar15 == 0) {
              *piVar6 = 0;
            }
            else {
              *piVar6 = iVar15 - (int)piVar6;
            }
            puVar16 = puVar4 + 5;
            puVar11[4] = puVar4[4];
            piVar6 = puVar11 + 5;
            bVar20 = puVar4[5] == 0;
            if (!bVar20) {
              puVar16 = (undefined4 *)((int)puVar16 + puVar4[5]);
              bVar20 = puVar16 == (undefined4 *)0x0;
            }
            if (bVar20) {
              *piVar6 = 0;
            }
            else {
              *piVar6 = (int)puVar16 - (int)piVar6;
            }
            iVar15 = puVar4[6];
            if (iVar15 == 0) {
              iVar15 = 0;
            }
            else {
              iVar15 = (int)(puVar4 + 6) + iVar15;
            }
            piVar6 = puVar11 + 6;
            if (iVar15 == 0) {
              *piVar6 = 0;
            }
            else {
              *piVar6 = iVar15 - (int)piVar6;
            }
            piVar6 = (int *)(iVar3 + iVar14 * 4);
            puVar11[7] = 0;
            iVar14 = iVar14 + 1;
            *piVar6 = (int)puVar11 - (int)piVar6;
          } while (iVar14 < (int)uVar19);
        }
        puVar5 = (uint *)(**(code **)(*param_1 + 8))(param_1,0x18,4);
        puVar5[4] = uVar19;
        *puVar5 = *puVar17;
        puVar5[2] = puVar17[2];
        *(int *)(iVar9 + 0x18) = (int)puVar5 - (iVar9 + 0x18);
      }
      iVar18 = iVar18 + 1;
    } while (iVar18 < iVar7);
  }
  return puVar1;
}
```
