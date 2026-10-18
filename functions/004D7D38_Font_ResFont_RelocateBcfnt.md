# `Font_ResFont_RelocateBcfnt` (0x004D7D38)

## 1. Overview
- **Subsystem:** UI / Font Engine (`nw::font::ResFont`)
- **Role:** Parses and relocates a raw in-memory `BCFNT` binary file. Converts relative section offsets into absolute virtual memory pointers for fast glyph lookup, and toggles the file header magic from `'CFNT'` (`0x544E4643`) to `'CFNU'` (`0x554E4643`, Unpacked).
- **Address:** `0x004D7D38`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Pointer to `nw::font::ResFont` instance structure.
- `param_2` (`int*`): Pointer to loaded `BCFNT` binary file in memory.
- **Return Value:** `uint32_t`: `1` on successful relocation and linking, `0` on validation error or corruption.

## 3. Algorithm & Section Relocation
1. Checks magic word:
   - If `*param_2 == 0x554E4643` (`'CFNU'`), the font is already unpacked in memory; traverses section list directly to find `'FINF'` (`0x464E4946`).
   - If not unpacked, validates `'CFNT'` (`0x544E4643`) header signature via `FUN_0048a2d0`.
2. Traverses section headers:
   - Reads section count from `*(ushort*)(param_2 + 4)`.
   - Reads first section offset from `*(ushort*)((int)param_2 + 6)`.
   - Iterates through all sections:
     - `'CMAP'` (`0x50414D43`): Character Map section. Relocates mapping table pointer at `piVar4[4] += (int)param_2`.
     - `'FINF'` (`0x464E4946`): Font Information section. Relocates font info pointers at `piVar4[4]`, `piVar4[5]`, `piVar4[6]`.
     - `'CWDH'` (`0x48445743`): Character Width section. Relocates width array pointer at `piVar4[3] += (int)param_2`.
     - `'TGLP'` (`0x504C4754`): Texture Glyph section. Relocates glyph sheet texture pointer at `piVar4[7] += (int)param_2`.
     - `'GLGR'` (`0x52474C47`): Glyph Group section.
   - Advances section pointer by section size `piVar4[1]`.
3. Marks file as unpacked:
   `*param_2 = 0x554E4643` (`'CFNU'`).
4. Links font resource pointers to `param_1`:
   Calls `FUN_004d7158(param_1, param_2, ...)`.
5. Returns `1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Font_ResFont_RelocateBcfnt(int param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  if (*(int *)(param_1 + 4) == 0) {
    if (*param_2 != 0x554e4643) {
      iVar3 = FUN_0048a2d0(param_2,0x544e4643,0x3000000,2,param_1,param_2);
      uVar2 = 0;
      if (iVar3 != 0) {
        piVar1 = (int *)0x0;
        iVar3 = 0;
        piVar4 = (int *)((uint)*(ushort *)((int)param_2 + 6) + (int)param_2);
        if ((short)param_2[4] != 0) {
          do {
            iVar5 = *piVar4;
            if (iVar5 == 0x50414d43) {
              if (piVar4[4] != 0) {
                piVar4[4] = piVar4[4] + (int)param_2;
              }
            }
            else if (iVar5 < 0x50414d43) {
              if (iVar5 == 0x464e4946) {
                piVar1 = piVar4 + 2;
                piVar4[4] = piVar4[4] + (int)param_2;
                if (piVar4[5] != 0) {
                  piVar4[5] = piVar4[5] + (int)param_2;
                }
                if (piVar4[6] != 0) {
                  piVar4[6] = piVar4[6] + (int)param_2;
                }
              }
              else {
                if (iVar5 != 0x48445743) {
                  return 0;
                }
                if (piVar4[3] != 0) {
                  piVar4[3] = piVar4[3] + (int)param_2;
                }
              }
            }
            else if (iVar5 == 0x504c4754) {
              piVar4[7] = piVar4[7] + (int)param_2;
            }
            else if (iVar5 != 0x52474c47) {
              return 0;
            }
            iVar3 = iVar3 + 1;
            piVar4 = (int *)((int)piVar4 + piVar4[1]);
          } while (iVar3 < (int)(uint)*(ushort *)(param_2 + 4));
        }
        *param_2 = 0x554e4643;
LAB_004d7ec4:
        if (piVar1 == (int *)0x0) {
          return 0;
        }
        FUN_004d7158(param_1,param_2);
        uVar2 = 1;
      }
      return uVar2;
    }
    iVar3 = 0;
    piVar1 = (int *)((uint)*(ushort *)((int)param_2 + 6) + (int)param_2);
    if (*(ushort *)(param_2 + 4) != 0) {
      do {
        if (*piVar1 == 0x464e4946) {
          piVar1 = piVar1 + 2;
          goto LAB_004d7ec4;
        }
        iVar3 = iVar3 + 1;
        piVar1 = (int *)((int)piVar1 + piVar1[1]);
      } while (iVar3 < (int)(uint)*(ushort *)(param_2 + 4));
    }
  }
  return 0;
}
```
