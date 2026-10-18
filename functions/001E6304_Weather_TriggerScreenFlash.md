# `Weather_TriggerScreenFlash` (0x001E6304)

## 1. Overview
- **Subsystem:** Weather / Gfx Screen Effects
- **Role:** Enqueues a full-screen color flash / fade overlay event into the 5-slot FIFO queue at `DAT_00951130` / `DAT_009AA64C`, setting dirty flag `DAT_00951108 = 1`. Used for thunderstorm lightning flashes (`1, 0, 10, 100`).
- **Address:** `0x001E6304`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`undefined1`): Flash mode flag (e.g. `1` = sudden white flash).
- `param_2` (`undefined4`): Start alpha / delay.
- `param_3` (`undefined4`): Duration / hold frames (e.g. `10` frames).
- `param_4` (`undefined4`): Fade decay frames / intensity (e.g. `100`).
- **Return Value:** `void`

## 3. Algorithm & Queue Layout
- Maintains a 5-slot rolling array for screen color overlays:
  - Mode bytes: `DAT_00951130` .. `DAT_00951134` (5 bytes).
  - Parameter 1: `DAT_009AA64C` .. `DAT_009AA65C` (5 words).
  - Parameter 2: `DAT_009AA660` .. `DAT_009AA670` (5 words).
  - Parameter 3: `DAT_009AA674` .. `DAT_009AA684` (5 words).
- If existing slots are active (`DAT_009AA638 != 0`), shifts older entries and inserts the new flash event into the first free entry.
- Sets global overlay active trigger flag: `DAT_00951108 = 1`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Weather_TriggerScreenFlash(undefined1 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  
  uVar1 = param_1;
  uVar2 = DAT_00951131;
  uVar3 = DAT_00951132;
  uVar4 = DAT_00951133;
  uVar5 = DAT_00951134;
  uVar6 = param_2;
  uVar7 = DAT_009aa650;
  uVar8 = DAT_009aa654;
  uVar9 = DAT_009aa658;
  uVar10 = DAT_009aa65c;
  uVar11 = param_3;
  uVar12 = DAT_009aa664;
  uVar13 = DAT_009aa668;
  uVar14 = DAT_009aa66c;
  uVar15 = DAT_009aa670;
  uVar16 = param_4;
  uVar17 = DAT_009aa678;
  uVar18 = DAT_009aa67c;
  uVar19 = DAT_009aa680;
  uVar20 = DAT_009aa684;
  if ((((DAT_009aa638 != 0) &&
       (uVar1 = DAT_00951130, uVar2 = param_1, uVar6 = DAT_009aa64c, uVar7 = param_2,
       uVar11 = DAT_009aa660, uVar12 = param_3, uVar16 = DAT_009aa674, uVar17 = param_4,
       DAT_009aa63c != 0)) &&
      (uVar2 = DAT_00951131, uVar3 = param_1, uVar7 = DAT_009aa650, uVar8 = param_2,
      uVar12 = DAT_009aa664, uVar13 = param_3, uVar17 = DAT_009aa678, uVar18 = param_4,
      DAT_009aa640 != 0)) &&
     ((uVar3 = DAT_00951132, uVar4 = param_1, uVar8 = DAT_009aa654, uVar9 = param_2,
      uVar13 = DAT_009aa668, uVar14 = param_3, uVar18 = DAT_009aa67c, uVar19 = param_4,
      DAT_009aa644 != 0 &&
      (uVar4 = DAT_00951133, uVar5 = param_1, uVar9 = DAT_009aa658, uVar10 = param_2,
      uVar14 = DAT_009aa66c, uVar15 = param_3, uVar19 = DAT_009aa680, uVar20 = param_4,
      DAT_009aa648 != 0)))) {
    uVar5 = DAT_00951134;
    uVar10 = DAT_009aa65c;
    uVar15 = DAT_009aa670;
    uVar20 = DAT_009aa684;
  }
  DAT_009aa684 = uVar20;
  DAT_009aa680 = uVar19;
  DAT_009aa67c = uVar18;
  DAT_009aa678 = uVar17;
  DAT_009aa674 = uVar16;
  DAT_009aa670 = uVar15;
  DAT_009aa66c = uVar14;
  DAT_009aa668 = uVar13;
  DAT_009aa664 = uVar12;
  DAT_009aa660 = uVar11;
  DAT_009aa65c = uVar10;
  DAT_009aa658 = uVar9;
  DAT_009aa654 = uVar8;
  DAT_009aa650 = uVar7;
  DAT_009aa64c = uVar6;
  DAT_00951134 = uVar5;
  DAT_00951133 = uVar4;
  DAT_00951132 = uVar3;
  DAT_00951131 = uVar2;
  DAT_00951130 = uVar1;
  DAT_00951108 = 1;
  return;
}
```
