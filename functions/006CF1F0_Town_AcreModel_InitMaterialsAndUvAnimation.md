# `Town_AcreModel_InitMaterialsAndUvAnimation` (0x006CF1F0)

## 1. Overview
- **Subsystem:** Town / Background Graphics
- **Role:** Resolves material bindings for a town acre 3D model and activates UV scroll animation on river and ocean water surfaces.
- **Address:** `0x006CF1F0`
- **Status:** `done`

## 2. Arguments
- `param_1` (`undefined1*` / `AcreModelStruct*`): Pointer to acre model runtime descriptor.
- `param_2` (`undefined2`): Acre model ID.
- `param_3` / `param_4`: Acre grid coordinates.
- `param_5`: Pointer to parent BgModelMgr.
- `param_6` (`int`): Material animation activation flag (non-zero activates UV scrolling).
- `param_7` / `param_8`: Memory allocator references.

## 3. Algorithm & Behavior
1. **Material Lookup:** Queries CGFX material dictionary (`local_5c`) for all standard town surface materials:
   - `+0x38`: `m_ocean`
   - `+0x3c`: `m_river`
   - `+0x40`: `m_fall` (waterfall)
   - `+0x44`: `m_cliff`
   - `+0x48`: `m_beach`
   - `+0x4c`: `m_bottom` (riverbed)
   - `+0x50`: `m_railbridge`
   - `+0x54`: `m_railbridge_rock`
   - `+0x58`: `m_sp_wall0`
   - `+0x5c`: `m_sp_wall1`
   - `+0x60`: `m_grass`
   - `+0x64`: `m_shadow`
   - `+0x68`: `s_cliff`
2. **UV Animation Setup:**
   - If `param_6 != 0` and either `m_ocean` or `m_river` is present:
     - Initializes `MaterialAnim` coordinator at `param_1 + 0x18` via `Gfx_MaterialAnim_Build` (`FUN_004eb9a0`).
     - Binds animation player to model node via `FUN_004f008c(param_1 + 0xc, param_1 + 0x18, 0)`.
     - Sets animation speed to `2.0f` (`0x40000000`) via `Gfx_Anim_SetFrameRate` (`FUN_004eda00`).
3. **Completion:** Flags initialization complete `*param_1 = 1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Town_AcreModel_InitMaterialsAndUvAnimation(undefined1 *param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4,
                 int param_5,int param_6,undefined4 param_7,undefined4 param_8)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  int local_68;
  undefined4 local_64;
  undefined4 local_60;
  int local_5c;
  undefined1 auStack_58 [52];
  
  *(undefined2 *)(param_1 + 2) = param_2;
  piVar1 = (int *)(*(int *)(param_5 + 8) + 0x20);
  iVar5 = *piVar1;
  if (iVar5 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = (int)piVar1 + iVar5;
  }
  if (iVar5 == 0) {
    local_5c = 0;
  }
  else {
    local_5c = *(int *)(iVar5 + 0x28);
    if (local_5c == 0) {
      local_5c = 0;
    }
    else {
      local_5c = local_5c + iVar5 + 0x28;
    }
  }
  local_64 = 1;
  local_68 = 0;
  local_60 = 1;
  FUN_004f0218(param_1 + 0xc,local_5c,param_7,param_8);
  if (param_6 != 0) {
    local_68 = local_5c;
    iVar5 = FUN_004a8dec(&local_68,"m_ocean");
    iVar2 = FUN_004a8dec(&local_68,"m_river");
    if (iVar5 != 0 || iVar2 != 0) {
      local_68 = 0;
      Gfx_MaterialAnim_Build(param_1 + 0x18,param_1 + 0xc);
      FUN_004f008c(param_1 + 0xc,param_1 + 0x18,0);
      Gfx_Anim_SetFrameRate(0x40000000,param_1 + 0x18);
    }
  }
  uVar3 = Core_GetStateIndex();
  iVar5 = Core_CheckStateFlag(8,uVar3);
  if ((iVar5 != 0) && (*(int *)(*(int *)(param_5 + 8) + 0x6c) != 0)) {
    piVar1 = (int *)(*(int *)(param_5 + 8) + 0x70);
    iVar5 = *piVar1;
    if (iVar5 == 0) {
      iVar5 = 0;
    }
    else {
      iVar5 = (int)piVar1 + iVar5;
    }
    if (iVar5 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = *(int *)(iVar5 + 0x28);
      if (iVar2 == 0) {
        iVar2 = 0;
      }
      else {
        iVar2 = iVar2 + iVar5 + 0x28;
      }
    }
    if (iVar2 != 0) {
      local_68 = 0;
      Gfx_MaterialAnim_Build(param_1 + 0x18,param_1 + 0xc);
      FUN_004f008c(param_1 + 0xc,param_1 + 0x18,0);
    }
  }
  FUN_004f03cc(param_1 + 0xc);
  *(undefined4 *)(param_1 + 4) = param_3;
  *(undefined4 *)(param_1 + 8) = param_4;
  FUN_004dbcd8(auStack_58,param_3,param_4);
  FUN_004ed520(param_1 + 0xc,auStack_58);
  FUN_004ecd78(param_1 + 0xc);
  uVar3 = FUN_004a8dec(&local_5c,"m_ocean");
  *(undefined4 *)(param_1 + 0x38) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_river");
  *(undefined4 *)(param_1 + 0x3c) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_fall");
  *(undefined4 *)(param_1 + 0x40) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_grass");
  *(undefined4 *)(param_1 + 0x60) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_cliff");
  *(undefined4 *)(param_1 + 0x44) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_beach");
  *(undefined4 *)(param_1 + 0x48) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_bottom");
  *(undefined4 *)(param_1 + 0x4c) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_railbridge");
  *(undefined4 *)(param_1 + 0x50) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_railbridge_rock");
  *(undefined4 *)(param_1 + 0x54) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_sp_wall0");
  *(undefined4 *)(param_1 + 0x58) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_sp_wall1");
  *(undefined4 *)(param_1 + 0x5c) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"m_shadow");
  *(undefined4 *)(param_1 + 100) = uVar3;
  uVar3 = FUN_004a8dec(&local_5c,"s_cliff");
  *(undefined4 *)(param_1 + 0x68) = uVar3;
  *param_1 = 1;
  return;
}
```
