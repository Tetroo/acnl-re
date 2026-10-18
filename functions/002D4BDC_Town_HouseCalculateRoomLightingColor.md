# Function: Town_HouseCalculateRoomLightingColor (0x002D4BDC)

## 1. Metadata
- **Address:** `0x002D4BDC`
- **Subsystem:** `Town` (Housing / Lighting Subsystem)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Town_HouseCalculateRoomLightingColor` computes the internal ambient lighting RGBA color for a room inside the player's house.
It iterates across 12 short coefficients stored in the `RoomRecord` header at offsets `+0x00`..`+0x17` (`short[12]`). For each coefficient:
1. Converts the 16-bit signed integer to a floating-point scalar via `VectorSignedToFloat`.
2. Multiplies by the corresponding lighting basis matrix extracted via `FUN_0061493c()` (stride 36 bytes / `0x24`):
   - Red channel component from offset `+0x10`.
   - Green channel component from offset `+0x14`.
   - Blue channel component from offset `+0x18`.
3. Normalizes the resulting color vector via `FUN_005696bc(&local_28)`.
4. Quantizes the 4-component float vector $(R, G, B, 1.0)$ into 8-bit RGBA bytes via `FUN_0055f210`.
5. Stores the resulting RGBA color into bytes `+0x1A`, `+0x1B`, `+0x1C`, `+0x1D` of the `RoomRecord`.

---

## 3. Disassembly `[TOOL]`
```arm
002d4bdc: e92d41f0    push {r4, r5, r6, r7, r8, lr}
002d4be0: e24dd028    sub  sp, sp, #0x28
002d4be4: e1a04000    mov  r4, r0
002d4be8: e3a05000    mov  r5, #0
002d4bec: e58d500c    str  r5, [sp, #0xc]
002d4bf0: e58d5010    str  r5, [sp, #0x10]
002d4bf4: e58d5014    str  r5, [sp, #0x14]
002d4bf8: e3a0643f    mov  r6, #0x3f000000
002d4bfc: e2866601    add  r6, r6, #0x800000 ; 1.0f (0x3f800000)
002d4c00: e58d6018    str  r6, [sp, #0x18]
...
002d4cc8: eb0a2950    bl   FUN_0055f210
002d4ccc: e5dd0007    ldrb r0, [sp, #7]
002d4cd0: e5c4001a    strb r0, [r4, #0x1a]
002d4cd4: e5dd0006    ldrb r0, [sp, #6]
002d4cd8: e5c4001b    strb r0, [r4, #0x1b]
002d4cdc: e5dd0005    ldrb r0, [sp, #5]
002d4ce0: e5c4001c    strb r0, [r4, #0x1c]
002d4ce4: e5dd0004    ldrb r0, [sp, #4]
002d4ce8: e5c4001d    strb r0, [r4, #0x1d]
002d4cec: e28dd028    add  sp, sp, #0x28
002d4cf0: e8bd81f0    pop  {r4, r5, r6, r7, r8, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Town_HouseCalculateRoomLightingColor(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  uint in_fpscr;
  float fVar5;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 local_2d;
  float local_28;
  float local_24;
  float local_20;
  undefined4 uStack_1c;
  
  local_28 = 0.0;
  local_24 = 0.0;
  iVar3 = 0;
  local_20 = 0.0;
  uStack_1c = 0x3f800000; // 1.0f
  do {
    iVar1 = FUN_0061493c();
    psVar4 = (short *)(param_1 + iVar3 * 2);
    fVar5 = (float)VectorSignedToFloat((int)*psVar4, (byte)(in_fpscr >> 0x16) & 3);
    local_28 = local_28 + *(float *)(iVar1 + iVar3 * 0x24 + 0x10) * fVar5;
    iVar1 = FUN_0061493c();
    fVar5 = (float)VectorSignedToFloat((int)*psVar4, (byte)(in_fpscr >> 0x16) & 3);
    local_24 = local_24 + *(float *)(iVar1 + iVar3 * 0x24 + 0x14) * fVar5;
    iVar2 = FUN_0061493c();
    iVar1 = iVar3 * 0x24;
    iVar3 = iVar3 + 1;
    fVar5 = (float)VectorSignedToFloat((int)*psVar4, (byte)(in_fpscr >> 0x16) & 3);
    local_20 = local_20 + *(float *)(iVar2 + iVar1 + 0x18) * fVar5;
  } while (iVar3 < 0xc);
  
  FUN_005696bc(&local_28);
  local_30 = 0xff;
  local_2f = 0;
  local_2e = 0;
  local_2d = 0;
  FUN_0055f210(local_28, local_24, local_20, uStack_1c, &local_30);
  *(undefined1 *)(param_1 + 0x1a) = local_2d;
  *(undefined1 *)(param_1 + 0x1b) = local_2e;
  *(undefined1 *)(param_1 + 0x1c) = local_2f;
  *(undefined1 *)(param_1 + 0x1d) = local_30;
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- `param_1`: RoomRecord pointer (`0x302` bytes).
- `+0x00`..`+0x17`: 12 short integers (`short[12]`) representing color weightings of placed furniture.
- `+0x1A`..`+0x1D`: Resulting RGBA ambient lighting color.
