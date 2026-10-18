# `Font_LoadCoreFonts` (0x0052D490)

## 1. Overview
- **Subsystem:** UI / Font Engine
- **Role:** Master loader for the 4 core Nintendo BCFNT fonts used throughout Animal Crossing: New Leaf:
  1. `"Garden_msg_size16"` (Main dialogue and UI body font, 16px)
  2. `"Garden_ruby"` (Furigana annotations above Japanese Kanji characters)
  3. `"Garden_no"` (Numeric digits font for clock, Bells counter, quantities)
  4. `"Garden_no_f16"` (Fixed-width numeric digits font for tables and counters)
- **Address:** `0x0052D490`
- **Status:** `done`

## 2. Arguments
- None (operates on global font manager singleton at `DAT_009519b8`).
- **Return Value:** `uint32_t`: Bitwise AND of all 4 font load states (`1` when all 4 fonts are completely loaded into VRAM/memory, `0` otherwise).

## 3. Algorithm & Memory Layout
1. If font manager singleton `DAT_009519b8 == 0`:
   - Allocates `0x80C` bytes from heap via `FUN_001312a4(0x80C, 0, 4)`.
   - Initializes 5 font slot descriptors with stride `0x198` (408 bytes) each.
   - Sets singleton pointer: `DAT_009519b8 = iVar1 - 0x670`.
2. Registers font paths via `Font_InitFontPathAndSpecifier`:
   - Slot 0 (`+0x10`): `"Garden_msg_size16"` (flag byte at `+0x1A1`)
   - Slot 1 (`+0x1A8`): `"Garden_ruby"` (flag byte at `+0x339`)
   - Slot 2 (`+0x340`): `"Garden_no"` (flag byte at `+0x4D1`)
   - Slot 3 (`+0x4D8`): `"Garden_no_f16"` (flag byte at `+0x669`)
3. Dispatches asynchronous RomFS loads via `Font_ResFont_LoadFromRomfs` (`FUN_0052d7c4`):
   - `uVar2 = Font_ResFont_LoadFromRomfs(DAT_009519b8 + 0x10)`
   - `uVar3 = Font_ResFont_LoadFromRomfs(DAT_009519b8 + 0x1A8)`
   - `uVar4 = Font_ResFont_LoadFromRomfs(DAT_009519b8 + 0x340)`
   - `uVar5 = Font_ResFont_LoadFromRomfs(DAT_009519b8 + 0x4D8)`
4. Returns composite status: `uVar5 & uVar2 & uVar3 & uVar4`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
uint Font_LoadCoreFonts(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  if (DAT_009519b8 == 0) {
    iVar1 = FUN_001312a4(0x80c,0,4);
    if (iVar1 == 0) {
      DAT_009519bc = (undefined4 *)0x0;
      DAT_009519b8 = 0;
    }
    else {
      DAT_009519bc = (undefined4 *)FUN_001320f0(iVar1,0,3);
      *DAT_009519bc = &DAT_0090263c;
      iVar1 = FUN_0052d964(iVar1 + 0x10,1);
      iVar1 = FUN_0052d964(iVar1 + 0x198,0);
      iVar1 = FUN_0052d964(iVar1 + 0x198,0);
      iVar1 = FUN_0052d964(iVar1 + 0x198,0);
      iVar1 = FUN_0052d964(iVar1 + 0x198,1);
      DAT_009519b8 = iVar1 + -0x670;
      *(undefined1 *)(iVar1 + 0x198) = 0;
    }
  }
  iVar1 = DAT_009519b8;
  if (*(char *)(DAT_009519b8 + 0x1a1) == '\0') {
    FUN_0052d8b0(DAT_009519b8 + 0x10,"Garden_msg_size16",1,0);
  }
  if (*(char *)(iVar1 + 0x339) == '\0') {
    FUN_0052d8b0(iVar1 + 0x1a8,"Garden_ruby",1,0);
  }
  if (*(char *)(iVar1 + 0x4d1) == '\0') {
    FUN_0052d8b0(iVar1 + 0x340,"Garden_no",1,0);
  }
  if (*(char *)(iVar1 + 0x669) == '\0') {
    FUN_0052d8b0(iVar1 + 0x4d8,"Garden_no_f16",1,0);
  }
  uVar2 = FUN_0052d7c4(iVar1 + 0x10);
  uVar3 = FUN_0052d7c4(iVar1 + 0x1a8);
  uVar4 = FUN_0052d7c4(iVar1 + 0x340);
  uVar5 = FUN_0052d7c4(iVar1 + 0x4d8);
  return uVar5 & uVar2 & uVar3 & uVar4;
}
```
