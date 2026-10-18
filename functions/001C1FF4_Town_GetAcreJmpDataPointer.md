# `Town_GetAcreJmpDataPointer` (0x001C1FF4)

## 1. Overview
- **Subsystem:** Town / Terrain Collision
- **Role:** Returns the memory pointer to the 2,560-byte (`0xA00`) height and collision data block for a given acre ID. Dispatches between outdoor town acres and indoor room configurations based on threshold `0x109` (265).
- **Address:** `0x001C1FF4`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int`): Field manager context containing loaded buffer pointers:
  - `+0xD0`: Pointer to `grd_jmp.bin` buffer (outdoor).
  - `+0x1BC`: Pointer to `idr_jmp.bin` buffer (indoor).
- `param_2` (`uint`): Acre Model ID ($0 \dots 360$).

## 3. Mathematical Formula
- **Outdoor Acres (`param_2 < 0x109` = 265):**
  $$\text{Ptr} = \text{grd\_buf} + (\text{acreId} \times 0xA00) = \text{grd\_buf} + (\text{acreId} \times 2560)$$
- **Indoor Rooms (`param_2 >= 0x109`):**
  $$\text{Ptr} = \text{idr\_buf} + (\text{acreId} \times 0xA00) - 0xA5A00 = \text{idr\_buf} + ((\text{acreId} - 265) \times 2560)$$
  *(Note: $265 \times 2560 = 678,400 = \text{0xA5A00}$)*

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Town_GetAcreJmpDataPointer(int param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_2 < 0x109) {
    iVar1 = Town_IsOutdoorAcreId();
    iVar2 = 0;
    if (iVar1 != 0) {
      iVar2 = *(int *)(param_1 + 0xd0);
    }
    if (iVar1 != 0 && iVar2 != 0) {
      return *(int *)(param_1 + 0xd0) + param_2 * 0xa00;
    }
  }
  else {
    iVar1 = Town_IsIndoorAcreId(param_2);
    iVar2 = 0;
    if (iVar1 != 0) {
      iVar2 = *(int *)(param_1 + 0x1bc);
    }
    if (iVar1 != 0 && iVar2 != 0) {
      return *(int *)(param_1 + 0x1bc) + param_2 * 0xa00 + -0xa5a00;
    }
  }
  return 0;
}
```
