# `Font_InitFontPathAndSpecifier` (0x0052D8B0)

## 1. Overview
- **Subsystem:** UI / Font Engine
- **Role:** Formats the RomFS path `"Font/%s.bcfnt"` for a requested font resource and initializes the font descriptor structure (`0x198` = 408 bytes).
- **Address:** `0x0052D8B0`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Base address of target font descriptor struct.
- `param_2` (`const char*`): Name of the font (e.g. `"Garden_msg_size16"`).
- `param_3` (`char`): Boolean flag (priority / preload). Stored at `param_1 + 400` (`0x190`).
- `param_4` (`int`): Memory allocator pointer, or `0` for default system allocator `DAT_00951c84`.
- **Return Value:** `undefined1*`: Allocator pointer.

## 3. Algorithm
1. Formats filename string at `param_1 + 0x14C` using format string `"%s.bcfnt"`.
2. Formats full RomFS directory path at `param_1 + 0x100` using format string `"Font/%s"`.
3. Stores priority flag: `*(char*)(param_1 + 400) = param_3`.
4. Stores allocator at `param_1 + 0x194` (defaults to `DAT_00951c84` if `param_4 == 0`).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined1 * Font_InitFontPathAndSpecifier(int param_1,undefined4 param_2,undefined1 param_3,int param_4)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 auStack_38 [20];
  undefined1 auStack_24 [12];
  
  uVar1 = FUN_0054969c(auStack_38,param_1 + 0x14c);
  uVar1 = FUN_00544044(uVar1,"%s.bcfnt");
  FUN_00544044(uVar1,param_2);
  FUN_00543f70();
  uVar1 = FUN_0054969c(auStack_38,param_1 + 0x100);
  uVar1 = FUN_00544044(uVar1,"Font/%s");
  (**(code **)(*(int *)(param_1 + 0x14c) + 8))(param_1 + 0x14c);
  FUN_00544044(uVar1,*(undefined4 *)(param_1 + 0x150));
  FUN_00543f70();
  *(undefined1 *)(param_1 + 400) = param_3;
  puVar2 = DAT_00951c84;
  if (param_4 == 0) {
    *(undefined1 **)(param_1 + 0x194) = DAT_00951c84;
  }
  else {
    *(int *)(param_1 + 0x194) = param_4;
    puVar2 = auStack_24;
  }
  return puVar2;
}
```
