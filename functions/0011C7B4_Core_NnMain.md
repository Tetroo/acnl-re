# `Core_NnMain` (`0x0011C7B4`)

- **Address:** `0x0011C7B4` (called from `entry` @ `0x00100000`)
- **Subsystem:** `Core`
- **Status:** `done`

## Summary
Main CTR application entry (`nnMain`). Initializes the main heap (`0x31b8000` bytes `[TOOL]`), OS/FS services, applet readiness (`Core_Main_EntryPoint` `0x0011d538`), constructs `"FrameworkCtr"` (`0x0011cfa8`, `DAT_009519c4`, vtable `0x008ED6C8`), loads `static.crs` / `.crr/static.crr` (`0x0011d470`), sets up display buffers (`0x0011ccc4`), and enters `Core_SeadFramework_Run` (`0x00560C20`) via `vtable +0x10` (verified in disassembly `0x0011c940..0x0011ca7c`).

## Decompiled Implementation (`[TOOL]` Literal Ghidra Output)
Note: Ghidra's function body boundary ends at `0x0011c983` (`Core_HeapAllocate`), while instructions continue linearly through `0x0011ca7c` (`blx r12` -> `Core_SeadFramework_Run`).

```c
void Core_NnMain(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_34;
  
  FUN_0011d458();
  FUN_0011cfe4();
  FUN_0011d2d4();
  FUN_0011d4dc(&local_110);
  FUN_0011d258();
  local_110 = 0x31b8000;
  thunk_FUN_00125264(&local_110);
  FUN_0011d61c();
  if (DAT_00ae43b8 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *DAT_00ae43c0;
  }
  local_34 = 0;
  if (iVar2 == 0) {
    local_34 = 1;
  }
  else {
    local_34 = FUN_0012c430(DAT_00974338);
  }
  FUN_0011d350();
  FUN_0011d680();
  FUN_0011d328();
  FUN_0011ecb0();
  FUN_00304638(DAT_00974338);
  thunk_FUN_0011f148();
  FUN_0011d7e0();
  Core_Main_EntryPoint();
  FUN_0011d514();
  local_10c = FUN_0011e364(0x1e);
  local_84 = 0x1a0;
  local_88 = 0x100;
  local_80 = 0x100;
  local_7c = 0x140;
  uStack_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  local_58 = 0x3f800000;
  local_64 = 0x3e99999a;
  local_60 = 0x3e99999a;
  local_5c = 0x3f800000;
  local_54 = 0x100000;
  local_48 = 0x600000;
  local_4c = 0;
  local_40 = 0;
  local_44 = 0x8051;
  local_3c = 0x4000;
  local_50 = 0xc00;
  local_68 = 2;
  if (DAT_00ae43b8 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *DAT_00ae43c0;
  }
  local_4c = FUN_0011d694(iVar2);
  local_64 = DAT_00ae431c;
  local_60 = DAT_00ae4320;
  local_5c = DAT_00ae4324;
  local_58 = DAT_00ae4328;
  local_44 = 0x8d62;
  if (DAT_00ae43b8 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *DAT_00ae43c0;
  }
  uVar1 = FUN_0011ea54(0,iVar2,"FrameworkCtr",0x20);
  Core_HeapAllocate(0x178,uVar1,4);
  return;
}
```
