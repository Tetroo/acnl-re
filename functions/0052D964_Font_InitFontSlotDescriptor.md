# `Font_InitFontSlotDescriptor` (0x0052D964)

## 1. Overview
- **Subsystem:** UI / Font Engine
- **Role:** Constructor and field initializer for a font slot descriptor structure (`0x198` = 408 bytes), constructing the embedded `nw::font::ResFont` instance at offset `+0x178`.
- **Address:** `0x0052D964`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined1*`): Base pointer to 408-byte font slot buffer.
- `param_2` (`undefined1`): Priority / preload flag (stored at byte `*param_1`).
- **Return Value:** `void`.

## 3. Algorithm
1. Sets priority flag `*param_1 = param_2` and resets state byte `param_1[1] = 0`.
2. Initializes internal string buffers at `param_1 + 4` via `FUN_0012ca74` and `FUN_0012caa0`.
3. Binds vtable pointer `*puVar2 = &PTR_LAB_008ea44c`.
4. Constructs `nw::font::ResFont` object at `puVar2 + 0x59` (`+0x178`) via constructor `FUN_004d7fa8`.
5. Clears state flags:
   - `*(char*)(iVar1 + 0x18) = 0`
   - `*(char*)(iVar1 + 0x19) = 0`
   - `*(int*)(iVar1 + 0x1C) = 0`

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Font_InitFontSlotDescriptor(undefined1 *param_1,undefined1 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  *param_1 = param_2;
  param_1[1] = 0;
  iVar1 = FUN_0012ca74(param_1 + 4);
  FUN_002f8280(iVar1 + 0x10,0xec);
  puVar2 = (undefined4 *)FUN_0012caa0(iVar1 + 0x10);
  puVar3 = puVar2 + 0x3b;
  *puVar2 = &PTR_LAB_008ea44c;
  puVar2[0x3c] = puVar2 + 0x3e;
  *puVar3 = &DAT_0090440c;
  puVar2[0x3d] = 0x40;
  *(undefined1 *)(puVar2[0x3c] + 0x3f) = 0;
  *puVar3 = &DAT_00903ff0;
  *(undefined1 *)puVar2[0x3c] = 0;
  puVar4 = puVar2 + 0x4e;
  *puVar3 = &DAT_009037d0;
  puVar2[0x50] = 0x20;
  *puVar4 = &DAT_0090440c;
  puVar2[0x4f] = puVar2 + 0x51;
  *(undefined1 *)((int)puVar2 + 0x163) = 0;
  *puVar4 = &DAT_00903fa0;
  *(undefined1 *)puVar2[0x4f] = 0;
  *puVar4 = &DAT_0090376c;
  iVar1 = FUN_004d7fa8(puVar2 + 0x59);
  *(undefined1 *)(iVar1 + 0x18) = 0;
  *(undefined1 *)(iVar1 + 0x19) = 0;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  return;
}
```
