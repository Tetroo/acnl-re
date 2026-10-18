# `Font_ResFont_LoadFromRomfs` (0x0052D7C4)

## 1. Overview
- **Subsystem:** UI / Font Engine
- **Role:** Three-state asynchronous loader for `BCFNT` font resources from RomFS. Drives the font lifecycle from uninitialized to pending read to relocation and memory ready.
- **Address:** `0x0052D7C4`
- **Status:** `done`

## 2. Arguments
- `param_1` (`char*`): Pointer to font descriptor structure (`0x198` bytes).
- **Return Value:** `uint32_t`: `1` if the font is fully loaded, relocated, and ready for glyph rendering (`state == 3`); `0` if load is in progress.

## 3. Algorithm & Lifecycle State Machine
Lifecycle byte is stored at `param_1[0x191]`:
- **State 0 (Uninitialized):**
  Sets `param_1[0x191] = 1`.
- **State 1 (Reading from RomFS):**
  Dispatches RomFS file read via `FUN_005be7e8(param_1 + 4, param_1 + 0x100, allocator, 0x80)`.
  Stores file handle / buffer pointer into `param_1[1]`.
  Transitions to State 2: `param_1[0x191] = 2`.
- **State 2 (Relocation & Texture Binding):**
  Retrieves raw BCFNT file buffer pointer from `*(int*)(param_1 + 8)`.
  Calls `Font_ResFont_RelocateBcfnt(param_1 + 0x178, uVar3)` (`0x004D7D38`).
  If relocation succeeds, allocates texture GPU memory via allocator callback `vtable slot 6` (`0x18`), and binds `nw::font::ResFont` structure via `FUN_0013b7c4`.
  Transitions to State 3: `param_1[0x191] = 3`.
- **State 3 (Ready):**
  Returns `1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
undefined4 Font_ResFont_LoadFromRomfs(char *param_1)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  
  cVar1 = param_1[0x191];
  bVar4 = cVar1 != '\0';
  if (!bVar4) {
    cVar1 = '\x01';
    param_1[0x191] = '\x01';
  }
  if (bVar4 && cVar1 != '\x01') {
LAB_0052d830:
    if (param_1[0x191] != '\x02') {
      if (param_1[0x191] == '\x03') {
        return 1;
      }
      return 0;
    }
  }
  else {
    if (*param_1 == '\0') {
      cVar1 = FUN_005be7e8(param_1 + 4,param_1 + 0x100,*(undefined4 *)(param_1 + 0x194),0x80);
    }
    else {
      iVar2 = FUN_005699cc(param_1 + 0x14);
      if (iVar2 == 0) goto LAB_0052d830;
      cVar1 = FUN_00569d54(param_1 + 0x14);
    }
    param_1[1] = cVar1;
    param_1[0x191] = '\x02';
  }
  if (*param_1 == '\0') {
    uVar3 = *(undefined4 *)(param_1 + 8);
  }
  else {
    uVar3 = *(undefined4 *)(param_1 + 0xe4);
  }
  iVar2 = FUN_004d7d38(param_1 + 0x178,uVar3);
  if (iVar2 != 0) {
    uVar3 = FUN_004d7f10(uVar3);
    iVar2 = (**(code **)(**(int **)(param_1 + 0x194) + 0x18))(*(int **)(param_1 + 0x194),uVar3,4);
    if (iVar2 != 0) {
      FUN_0013b7c4(param_1 + 0x178);
    }
  }
  param_1[0x191] = '\x03';
  return 1;
}
```
