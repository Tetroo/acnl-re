# Function: Core_Hid_ReadTouchEntries (0x00483100)

## 1. Metadata
- **Address:** `0x00483100`
- **Subsystem:** `Core` (HID / Touchscreen Subsystem)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Core_Hid_ReadTouchEntries` is the low-level Nintendo CTR SDK routine that retrieves touchscreen samples from the HID shared memory region (`hidSharedMem + 0xA8`).
The hardware HID service continuously populates a 32-entry (`0x20`) ring buffer with resistive touchscreen coordinates ($X \in [0..319], Y \in [0..239]$) and touch status flags.
To prevent torn reads without locking, the function implements a lockless double-check on the sequence counter timestamps (`uVar11 = param_1[4]`, `*param_1`, `param_1[1]`, `param_1[2]`, `param_1[3]`):
1. Samples the current write index `uVar8 = param_1[4]`.
2. Computes the count of new entries available since the caller's last poll `*param_6`.
3. Iterates over the ring buffer modulo 32 (`(uVar8 - iVar12 + 0x20) % 0x20`), copying 6 bytes per entry:
   - `x` coordinate (`uint16_t`)
   - `y` coordinate (`uint16_t`)
   - `touch` status (`uint16_t`: 1 = pressed, 0 = released)
4. Verifies that the header timestamps and index did not mutate during the read; if a race condition occurred, it retries cleanly.
5. Returns the count of copied entries in `*param_4`.

---

## 3. Disassembly `[TOOL]`
```arm
00483100: e92d4ff0    push {r4, r5, r6, r7, r8, r9, sl, fp, lr}
00483104: e24dd014    sub  sp, sp, #0x14
00483108: e3a0c000    mov  ip, #0
0048310c: e583c000    str  ip, [r3]
00483110: e3520000    cmp  r2, #0
00483114: da000054    ble  0048326c
00483118: e352001f    cmp  r2, #0x1f
0048311c: c3a0201f    movgt r2, #0x1f
...
00483238: e790400c    ldr  r4, [r0, ip]
0048323c: e1c140b0    strh r4, [r1]
00483240: e1a04824    lsr  r4, r4, #0x10
00483244: e1c140b2    strh r4, [r1, #2]
00483248: e790410c    ldr  r4, [r0, ip, lsl #2]
0048324c: e1c140b4    strh r4, [r1, #4]
...
0048326c: e28dd014    add  sp, sp, #0x14
00483270: e8bd8ff0    pop  {r4, r5, r6, r7, r8, r9, sl, fp, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Core_Hid_ReadTouchEntries(uint *param_1, int param_2, int param_3, int *param_4, uint *param_5, uint *param_6)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined2 *puVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  
  *param_4 = 0;
  if (0 < param_3) {
    if (0x1f < param_3) {
      param_3 = 0x1f;
    }
    do {
      uVar11 = param_1[4];
      uVar1 = *param_1;
      uVar5 = param_1[1];
      uVar2 = param_1[2];
      uVar6 = param_1[3];
      uVar8 = uVar11;
      if ((int)uVar11 < 1) {
        if (uVar11 != 0) {
          return;
        }
        if (uVar1 == uVar2 && uVar5 == uVar6) {
          if ((int)uVar5 < 0) {
            return;
          }
          uVar8 = 0x1f;
        }
      }
      uVar3 = *param_5;
      uVar7 = param_5[1];
      if ((int)(uVar7 - (uVar5 + (uVar3 < uVar1))) < 0 ==
          (SBORROW4(uVar7, uVar5) != SBORROW4(uVar7 - uVar5, (uint)(uVar3 < uVar1)))) {
        iVar10 = uVar8 - *param_6;
      }
      else if ((int)uVar6 < 0) {
        iVar10 = uVar8 + 1;
      }
      else {
        iVar10 = param_3;
        if ((int)(uVar7 - (uVar6 + (uVar3 < uVar2))) < 0 ==
            (SBORROW4(uVar7, uVar6) != SBORROW4(uVar7 - uVar6, (uint)(uVar3 < uVar2)))) {
          iVar10 = (uVar8 - *param_6) + 0x20;
        }
      }
      iVar12 = 0;
      if (param_3 < iVar10) {
        iVar10 = param_3;
      }
      if (0 < iVar10) {
        do {
          iVar4 = (int)((uVar8 - iVar12) + 0x20) % 0x20;
          puVar9 = (undefined2 *)(param_2 + iVar12 * 6);
          iVar12 = iVar12 + 1;
          *puVar9 = *(undefined2 *)((int)param_1 + iVar4 * 6 + 0x20);
          puVar9[1] = *(undefined2 *)((int)param_1 + iVar4 * 6 + 0x22);
          puVar9[2] = *(undefined2 *)((int)param_1 + iVar4 * 6 + 0x24);
        } while (iVar12 < iVar10);
      }
    } while (((param_1[4] != uVar11) || (*param_1 != uVar1 || param_1[1] != uVar5)) ||
            (param_1[2] != uVar2 || param_1[3] != uVar6));
    *param_4 = iVar10;
    *param_5 = uVar1;
    param_5[1] = uVar5;
    *param_6 = uVar8;
  }
  return;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- `param_1`: Pointer to the 3DS Touch Screen shared memory section (`hidSharedMem + 0xA8`).
- Ring buffer capacity: 32 entries (`0x20`).
- Entry size: 6 bytes (`uint16_t x`, `uint16_t y`, `uint16_t touch`).
- Coordinate range: $X \in [0 \dots 319], Y \in [0 \dots 239]$.
