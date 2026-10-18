# Function: Core_Hid_InitializeHidUser (0x00351224)

## 1. Metadata
- **Address:** `0x00351224`
- **Subsystem:** `Core` (HID / Service Initialization)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Core_Hid_InitializeHidUser` initializes the Nintendo CTR `hid:USER` service handle and maps the hardware HID shared memory block.
If the subsystem has not yet been initialized (`DAT_0097da40 == 0`):
1. Connects to the service named `"hid:USER"` via `FUN_00129dc4` (`nn::srv::GetServiceHandle`).
2. Issues `HIDUSER_GetHandles` via `FUN_00352fe0` to obtain shared memory and event handles.
3. Maps the shared memory page into application address space via `FUN_0013a2f4`.
4. Binds global subsystem pointers to their fixed offsets within the mapped shared memory (`DAT_00af3fec`):
   - `DAT_00af3fbc = DAT_00af3fec + 0x000` (Gamepad / Buttons ring buffer)
   - `DAT_00af3fc4 = DAT_00af3fec + 0x0A8` (Touch Screen ring buffer)
   - `DAT_00af3fcc = DAT_00af3fec + 0x108` (Circle Pad Pro / Extra stick)
   - `DAT_00af3fd8 = DAT_00af3fec + 0x158` (Accelerometer)
   - `DAT_00af3fe0 = DAT_00af3fec + 0x238` (Gyroscope)
5. Sets `DAT_0097da40 = 1` and returns `0` (Success).

---

## 3. Disassembly `[TOOL]`
```arm
00351224: e59f0008    ldr  r0, [pc, #8] ; 0x00351234
00351228: e5911008    ldr  r1, [r1, #8]
0035122c: e59f0004    ldr  r0, [pc, #4] ; 0x00351238
00351230: ea000007    b    00351054
...
00351080: e5d40000    ldrb r0, [r4]
00351084: e3500000    cmp  r0, #0
00351088: 1a000037    bne  0035116c
00351090: ebff6302    bl   FUN_00129ca0
003510c4: ebff633e    bl   FUN_00129dc4 ; GetServiceHandle("hid:USER")
...
00351108: e5951008    ldr  r1, [r5, #8] ; DAT_00af3fec
00351114: e28120a8    add  r2, r1, #0xa8 ; Touch Screen offset
00351120: e5832000    str  r2, [r3]      ; Store to DAT_00af3fc4
...
00351160: e5c40000    strb r0, [r4]      ; Set DAT_0097da40 = 1
00351164: e3a00000    mov  r0, #0
00351174: e8bd81f0    pop  {r4, r5, r6, r7, r8, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
undefined4 Core_Hid_InitializeHidUser(void)
{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  if (DAT_0097da40 == '\0') {
    uVar2 = FUN_00129ca0(0);
    if ((uVar2 & 0x3ff) != 0x3f9 && (int)uVar2 < 0) {
      FUN_00134274();
    }
    uVar1 = FUN_002faa60("hid:USER");
    iVar3 = FUN_00129dc4(&DAT_00980eac, "hid:USER", uVar1, 0);
    if (iVar3 < 0) {
      FUN_00134274();
    }
    iVar3 = FUN_00352fe0(&local_28, &local_24, &local_20, &local_1c, &local_18, &local_14);
    if (iVar3 < 0) {
      FUN_00134274();
    }
    FUN_0013a2f4(&DAT_00af3fe4, local_28, 0x2b0, 1);
    DAT_00af3fd8 = DAT_00af3fec + 0x158; // Accel
    DAT_00af3fbc = DAT_00af3fec;         // Pad
    DAT_00af3fc4 = DAT_00af3fec + 0xa8;  // Touch
    DAT_00af3fcc = DAT_00af3fec + 0x108; // Circle Pad Pro
    DAT_00af3fe0 = DAT_00af3fec + 0x238; // Gyro
    DAT_00af3fb8 = local_24;
    DAT_00af3fc0 = local_20;
    DAT_00af3fc8 = local_1c;
    DAT_00af3fd4 = local_18;
    DAT_00af3fdc = local_14;
    DAT_0097da40 = '\x01';
    uVar1 = 0;
  }
  else {
    uVar1 = 0xe0a04ff9;
  }
  return uVar1;
}
```

---

## 5. Architectural Context & Offsets `[DERIVED]`
- `"hid:USER"`: Standard CTR OS IPC port for human interface devices.
- `+0x00`: Pad buffer (Buttons / Stick).
- `+0xA8`: Touch screen buffer.
- `+0x108`: Extra analog stick.
- `+0x158`: Accelerometer buffer.
- `+0x238`: Gyroscope buffer.
