# 0x004A4B5C — `ResMaterial_BindTextureByName`

- **Address:** `0x004A4B5C`
- **Subsystem:** `Gfx` / `Res`
- **Status:** `done`
- **Source:** `[TOOL]` Ghidra decompile of `exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)

---

## Overview

Iterates through the 3 texture samplers (`Sampler 0, 1, 2`) stored at offset `+0x274` in `ResMaterialData`. For each valid sampler, compares the candidate texture name with the sampler's target name. When a match occurs, binds the texture data pointer via `FUN_004a8000` and recalculates the combined texture hash at offset `+0x2B0`.

---

## Decompiled Implementation (Literal from Ghidra)

```c
void ResMaterial_BindTextureByName(int *param_1, undefined4 param_2, undefined4 param_3)
{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int local_38;
  undefined4 local_34;
  int *piStack_30;
  undefined4 local_2c;
  undefined4 uStack_28;
  
  uVar5 = 0;
  uVar6 = *(uint *)(*param_1 + 0x2ac);
  local_34 = param_3;
  piStack_30 = param_1;
  local_2c = param_2;
  uStack_28 = param_3;
  do {
    piVar2 = (int *)(uVar5 * 4 + 0x274 + *param_1);
    local_38 = *piVar2;
    if (local_38 == 0) {
      local_38 = 0;
    }
    else {
      local_38 = local_38 + (int)piVar2;
    }
    if (local_38 != 0) {
      iVar3 = *(int *)(local_38 + 8);
      if (iVar3 == 0) {
        puVar1 = (uint *)0x0;
      }
      else {
        puVar1 = (uint *)(local_38 + 8 + iVar3);
      }
      if ((puVar1 != (uint *)0x0) && ((~*puVar1 & 0x20000004) != 0)) {
        puVar1 = (uint *)0x0;
      }
      if (puVar1 != (uint *)0x0) {
        uVar4 = puVar1[6];
        if (uVar4 == 0) {
          iVar3 = 0;
        }
        else {
          iVar3 = (int)(puVar1 + 6) + uVar4;
        }
        iVar3 = FUN_002fa6f8(iVar3,local_2c);
        if (iVar3 == 0) {
          FUN_004a8000(&local_38,local_34);
        }
      }
      iVar3 = *(int *)(local_38 + 8);
      if (iVar3 == 0) {
        piVar2 = (int *)0x0;
      }
      else {
        piVar2 = (int *)(local_38 + 8 + iVar3);
      }
      if (*piVar2 == 0x20000004) {
        iVar3 = piVar2[7];
        if (iVar3 == 0) {
          piVar2 = (int *)0x0;
        }
        else {
          piVar2 = (int *)((int)(piVar2 + 7) + iVar3);
        }
      }
      if (uVar5 != 0) {
        piVar2 = (int *)((int)piVar2 << ((uVar5 & 0x1f) << 3) |
                        (uint)piVar2 >> (uVar5 * -8 + 0x20 & 0xff));
      }
      uVar6 = uVar6 ^ (uint)piVar2;
    }
    uVar5 = uVar5 + 1;
  } while ((int)uVar5 < 3);
  *(uint *)(*param_1 + 0x2b0) = uVar6;
  return;
}
```

---

## Technical Details

- **Input Parameters:**
  - `param_1`: Pointer to `ResMaterialData*`
  - `param_2`: Pointer to candidate texture name string (C-string)
  - `param_3`: Pointer to `ResTextureData` (texture payload to bind)
- **Key Offsets `[TOOL]`:**
  - `+0x274`: Array of 3 relative pointers to texture samplers (`Sampler 0`, `Sampler 1`, `Sampler 2`)
  - `+0x08` (within sampler): Pointer to texture descriptor object (Magic `0x20000004`)
  - `+0x18` (within descriptor): Relative offset to target texture name string
  - `+0x2B0`: Cumulative XOR texture hash combining bound texture addresses
