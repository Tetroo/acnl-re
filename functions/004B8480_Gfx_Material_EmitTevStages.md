# `Gfx_Material_EmitTevStages` (`0x004B8480`)

- **Address:** `0x004B8480` (`0x004B8480 - 0x004B8833`)
- **Subsystem:** `Gfx`
- **Status:** `done`

## Summary
Packs up to 6 PICA200 TevStage combiners (`GPUREG_TEXENV0..5`: `0xC0, 0xC8, 0xD0, 0xD8, 0xF0, 0xF8`), `GPUREG_TEXENV_BUFFER_COLOR` (`0xFD`), and `GPUREG_TEXENV_UPDATE_BUFFER` (`0xE0`) from material stage descriptors (`0x0073CBD4`).

## Decompiled Implementation (`[TOOL]` Literal Ghidra Output)

```c
uint * Gfx_Material_EmitTevStages(undefined4 param_1,uint *param_2,int param_3)
{
  // ... (local lookup tables: local_160, local_f0, local_140, local_110, local_b8, local_d0)
  local_d0[0] = 0xc0;
  local_d0[1] = 200; // 0xc8
  local_d0[2] = 0xd0;
  local_d0[3] = 0xd8;
  local_d0[4] = 0xf0;
  local_d0[5] = 0xf8;
  uVar13 = 0;
  local_b8[4] = (*(uint *)(param_3 + 0x30) & 0x1ff) >> 6;
  if (5 < local_b8[4]) {
    local_b8[4] = 6;
  }
  if (local_b8[4] != 0) {
    local_a4 = 6 - local_b8[4];
    do {
      iVar2 = FUN_0073cbd4(param_3);
      puVar8 = (uint *)(iVar2 + uVar13 * 0xc);
      uVar14 = *(uint *)(param_3 + (puVar8[2] & 0xf) * 4 + 0x10);
      uVar19 = *(uint *)(param_3 + ((puVar8[2] & 0xf0) >> 2) + 0x10);
      iVar2 = local_a4 + uVar13;
      // ... emits 6-word PICA200 TEXENV command (0x804f0000 | reg)
      uVar13 = uVar13 + 1;
    } while (uVar13 < local_b8[4]);
  }
  *param_2 = *(uint *)(param_3 + 0x10);
  param_2[1] = 0xf00fd;
  param_2[3] = 0x200e0;
  param_2[2] = local_2c;
  return param_2 + 4;
}
```
