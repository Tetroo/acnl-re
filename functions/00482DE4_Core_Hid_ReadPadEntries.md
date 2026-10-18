# Function: Core_Hid_ReadPadEntries (0x00482DE4)

## 1. Metadata
- **Address:** `0x00482DE4`
- **Subsystem:** `Core` (HID / Gamepad Input)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Core_Hid_ReadPadEntries` is the low-level Nintendo CTR SDK routine that retrieves button states and Circle Pad coordinates from the HID shared memory region (`hidSharedMem + 0x00`).
The hardware HID service populates an 8-entry (`0..7`) ring buffer with controller state entries:
- `buttons` (`uint32_t` bitmask of A, B, Select, Start, D-Pad, L, R, X, Y)
- `touch/extra` (`uint32_t`)
- `circlePadX` (`int16_t`, $-156 \dots +156$)
- `circlePadY` (`int16_t`, $-156 \dots +156$)

The function implements the CTR lockless double-check on start/end timestamps (`*param_1`, `param_1[1]`, `param_1[2]`, `param_1[3]`) and index (`param_1[4]`) to guarantee atomic reads from shared memory without kernel mutexes.

---

## 3. Disassembly `[TOOL]`
```arm
00482de4: e92d4ff0    push {r4, r5, r6, r7, r8, r9, sl, fp, lr}
00482de8: e24dd014    sub  sp, sp, #0x14
00482dec: e3a0c000    mov  ip, #0
00482df0: e583c000    str  ip, [r3]
00482df4: e3520000    cmp  r2, #0
00482df8: da00005b    ble  00482f6c
00482dfc: e3520007    cmp  r2, #7
00482e00: c3a02007    movgt r2, #7
...
00482f3c: e080428c    add  r4, r0, ip, lsl #5
00482f40: e8940007    ldmia r4, {r0, r1, r2}
00482f44: e8810007    stmia r1, {r0, r1, r2}
...
00482f6c: e28dd014    add  sp, sp, #0x14
00482f70: e8bd8ff0    pop  {r4, r5, r6, r7, r8, r9, sl, fp, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Core_Hid_ReadPadEntries(uint *param_1, int param_2, int param_3, int *param_4, uint *param_5, uint *param_6)
{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint *puVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  
  *param_4 = 0;
  if (0 < param_3) {
    if (7 < param_3) {
      param_3 = 7;
    }
    do {
      uVar6 = param_1[4];
      uVar10 = *param_1;
      uVar11 = param_1[1];
      uVar1 = param_1[2];
      uVar4 = param_1[3];
      uVar7 = uVar6;
      if ((int)uVar6 < 1) {
        if (uVar6 != 0) {
          return;
        }
        if (uVar4 == uVar11 && uVar1 == uVar10) {
          if ((int)uVar11 < 0) {
            return;
          }
          uVar7 = 7;
        }
      }
      uVar2 = *param_5;
      uVar5 = param_5[1];
      if ((int)(uVar5 - (uVar11 + (uVar2 < uVar10))) < 0 ==
          (SBORROW4(uVar5, uVar11) != SBORROW4(uVar5 - uVar11, (uint)(uVar2 < uVar10)))) {
        iVar12 = uVar7 - *param_6;
      }
      else if ((int)uVar4 < 0) {
        iVar12 = uVar7 + 1;
      }
      else {
        iVar12 = param_3;
        if ((int)(uVar5 - (uVar4 + (uVar2 < uVar1))) < 0 ==
            (SBORROW4(uVar5, uVar4) != SBORROW4(uVar5 - uVar4, (uint)(uVar2 < uVar1)))) {
          iVar12 = (uVar7 - *param_6) + 8;
        }
      }
      iVar8 = 0;
      if (param_3 < iVar12) {
        iVar12 = param_3;
      }
      if (0 < iVar12) {
        do {
          puVar9 = (uint *)(param_2 + iVar8 * 0x10);
          iVar3 = (int)((uVar7 - iVar8) + 8) % 8;
          *puVar9 = param_1[iVar3 * 4 + 10];
          iVar8 = iVar8 + 1;
          puVar9[1] = param_1[iVar3 * 4 + 0xb];
          puVar9[2] = param_1[iVar3 * 4 + 0xc];
          *(short *)(puVar9 + 3) = (short)param_1[iVar3 * 4 + 0xd];
          *(undefined2 *)((int)puVar9 + 0xe) = *(undefined2 *)((int)param_1 + iVar3 * 0x10 + 0x36);
        } while (iVar8 < iVar12);
      }
    } while (((param_1[4] != uVar6) || (*param_1 != uVar10 || param_1[1] != uVar11)) ||
            (uVar4 != param_1[3] || uVar1 != param_1[2]));
    *param_4 = iVar12;
    param_5[1] = uVar11;
    *param_5 = uVar10;
    *param_6 = uVar7;
  }
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- Base offset: `hidSharedMem + 0x00` (Pad section).
- Ring buffer capacity: 8 entries.
- Entry stride: 16 bytes (`0x10`).
- Fields: `uint32_t buttons`, `uint32_t extra`, `int16_t circlePadX`, `int16_t circlePadY`.
