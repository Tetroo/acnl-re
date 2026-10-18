# Function: Core_Input_PollAllDevices (0x0053F5B0)

## 1. Metadata
- **Address:** `0x0053F5B0`
- **Subsystem:** `Core` (HID / Master Input Poller)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Core_Input_PollAllDevices` is the central per-frame input update dispatcher executed at the beginning of the engine frame tick.
It sequentially polls all 4 hardware input subsystems of the Nintendo 3DS:
1. **Gamepad / Buttons (`bit 0`):** Polls via `Core_Input_UpdateControllerState` (`0x00353158`).
2. **Circle Pad (`bit 1`):** Polls analog stick coordinates via `FUN_0035229c`.
3. **Gyroscope / Accelerometer (`bit 2`):** Polls 6-axis motion sensors via `FUN_003526fc` / `FUN_003527c0`.
4. **Touch Screen (`bit 3`):** Polls resistive touch ring buffer via `FUN_00351270`.

The function sets/clears bits in the active hardware mask at offset `*(uint *)(param_1 + 0x1634)`:
- Bit 0 (`0x01`): Pad active
- Bit 1 (`0x02`): Circle Pad active
- Bit 2 (`0x04`): Motion active
- Bit 3 (`0x08`): Touch Screen active

---

## 3. Disassembly `[TOOL]`
```arm
0053f5b0: e92d41f0    push {r4, r5, r6, r7, r8, lr}
0053f5b4: e1a04000    mov  r4, r0
0053f5b8: e59405bc    ldr  r0, [r4, #0x15bc]
0053f5bc: e28415c0    add  r1, r4, #0x15c0
0053f5c0: ebff0ed4    bl   Core_Input_UpdateControllerState ; 0x00353158
0053f5c4: e2845534    add  r5, r4, #0x1634
0053f5c8: e3500000    cmp  r0, #0
0053f5cc: e5952000    ldr  r2, [r5]
0053f5d0: 03c22001    biceq r2, r2, #1
0053f5d4: 13822001    orrne r2, r2, #1
0053f5d8: e5852000    str  r2, [r5]
...
0053f684: ebff06f9    bl   FUN_00351270 ; Touch Poll
0053f688: e3500000    cmp  r0, #0
0053f68c: e5952000    ldr  r2, [r5]
0053f690: 03c22008    biceq r2, r2, #8
0053f694: 13822008    orrne r2, r2, #8
0053f698: e5852000    str  r2, [r5]
0053f69c: e8bd81f0    pop  {r4, r5, r6, r7, r8, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Core_Input_PollAllDevices(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4)
{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  
  // 1. Buttons / D-Pad
  iVar1 = Core_Input_UpdateControllerState(*(undefined4 *)(param_1 + 0x15bc), param_1 + 0x15c0, param_3, param_4, param_4);
  puVar3 = (uint *)(param_1 + 0x1634);
  if (iVar1 == 0) {
    uVar2 = *puVar3 & 0xfffffffe; // Clear bit 0
  }
  else {
    uVar2 = *puVar3 | 1;          // Set bit 0 (Pad active)
  }
  *puVar3 = uVar2;
  
  // 2. Circle Pad
  iVar1 = FUN_0035229c(*(undefined4 *)(param_1 + 0x15d0), param_1 + 0x15d4);
  if (iVar1 == 0) {
    uVar2 = *puVar3 & 0xfffffffd; // Clear bit 1
  }
  else {
    uVar2 = *puVar3 | 2;          // Set bit 1 (Stick active)
  }
  *puVar3 = uVar2;
  
  // 3. Motion Sensors
  if (*(int *)(param_1 + 0x15dc) != 0) {
    iVar1 = FUN_003526fc();
    if (iVar1 != 0) {
      *puVar3 = *puVar3 | 4;      // Set bit 2 (Motion active)
      FUN_003527c0(*(int *)(param_1 + 0x15dc), param_1 + 0x15e8, 1, param_1 + 0x15e0, 0xffffffff);
      goto LAB_0053f678;
    }
  }
  *puVar3 = *puVar3 & 0xfffffffb; // Clear bit 2
LAB_0053f678:

  // 4. Touch Screen
  if ((*(int *)(param_1 + 0x15f4) == 0) ||
     (iVar1 = FUN_00351270(*(int *)(param_1 + 0x15f4), param_1 + 0x15f8), iVar1 == 0)) {
    uVar2 = *puVar3 & 0xfffffff7; // Clear bit 3
  }
  else {
    uVar2 = *puVar3 | 8;          // Set bit 3 (Touch active)
  }
  *puVar3 = uVar2;
  return;
}
```

---

## 5. Architectural Context & PC Port Notes `[DERIVED]`
- In the PC Port, this function maps to the SDL2 event pump (`SDL_PollEvent`).
- Keyboard & Mouse / Gamepad events synthesize the active bits at `+0x1634`.
