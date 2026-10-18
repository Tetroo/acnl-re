# Function: UI_Touch_FilterAndSmoothSample (0x00351568)

## 1. Metadata
- **Address:** `0x00351568`
- **Subsystem:** `UI` (Touch / Gesture Smoothing)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`UI_Touch_FilterAndSmoothSample` filters and smooths raw coordinate samples from the Nintendo 3DS resistive touchscreen. Resistive touch displays frequently suffer from high-frequency sensor noise and micro-jitter.
The function implements:
1. Historical ring-buffer storage of recent samples at `param_7 + *(int*)(param_2 + 0x8ac) * 4`.
2. Delta-threshold test: evaluates historical variance against deadzone parameter `*(float*)(param_2 + 0x85c) / param_1`.
3. High-order polynomial smoothing factor:
   $$\text{ratio} = \frac{\Delta \text{samples}}{\text{max samples}}$$
   $$\text{factor} = \text{ratio}^{16} \quad (\text{calculated via 4 sequential squarings: } f = f^2; f = f^2; f = f^2; f = f^2)$$
4. Exponential moving average (EMA) blend:
   $$\text{filtered} = \text{pos} + (\text{average} - \text{pos}) \times \text{factor}$$
5. Deadzone clamping against `*(float*)(param_2 + 0x858)` to eliminate sub-pixel jitter when holding stylus stationary.

---

## 3. Disassembly `[TOOL]`
```arm
00351568: e92d4ff8    push {r3, r4, r5, r6, r7, r8, r9, sl, fp, lr}
0035156c: e59d802c    ldr  r8, [sp, #0x2c]
00351570: e59dc028    ldr  ip, [sp, #0x28]
00351574: e59148ac    ldr  r4, [r1, #0x8ac]
00351578: e788c104    str  ip, [r8, r4, lsl #2]
...
0035165c: e0090999    mul  r9, r9, r9
00351660: e0090999    mul  r9, r9, r9
00351664: e0090999    mul  r9, r9, r9
00351668: e0090999    mul  r9, r9, r9
...
00351714: e8bd8ff8    pop  {r3, r4, r5, r6, r7, r8, r9, sl, fp, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void UI_Touch_FilterAndSmoothSample(float param_1, int param_2, float *param_3, int *param_4, float *param_5, int param_6, int param_7)
{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  bool bVar8;
  uint in_fpscr;
  float fVar9;
  int iVar10;
  float fVar11;
  float fVar12;
  
  *(int *)(param_7 + *(int *)(param_2 + 0x8ac) * 4) = param_6;
  *param_4 = 1;
  fVar9 = *(float *)(param_2 + 0x85c) / param_1;
  uVar1 = in_fpscr & 0xfffffff | (uint)(0.0 <= fVar9) << 0x1d;
  if (SUB41(uVar1 >> 0x1d, 0)) {
    fVar9 = fVar9 + 0.5;
  }
  else {
    fVar9 = fVar9 - 0.5;
  }
  iVar10 = (int)fVar9;
  if (iVar10 == 0) {
    iVar10 = 1;
  }
  iVar6 = param_6 - iVar10;
  iVar10 = param_6 + iVar10;
  fVar9 = (float)VectorSignedToFloat(param_6, (byte)(uVar1 >> 0x16) & 3);
  *param_3 = fVar9;
  iVar4 = *(int *)(param_2 + 0x8ac);
  iVar7 = *(int *)(param_2 + 0x860);
  uVar3 = iVar4 - 1U & 0xff;
  do {
    iVar5 = *(int *)(param_7 + uVar3 * 4);
    bVar8 = SBORROW4(iVar5, iVar6);
    iVar2 = iVar5 - iVar6;
    if (iVar6 <= iVar5) {
      bVar8 = SBORROW4(iVar10, iVar5);
      iVar2 = iVar10 - iVar5;
    }
    if (iVar2 < 0 != bVar8) break;
    param_6 = param_6 + iVar5;
    uVar3 = uVar3 - 1 & 0xff;
    *param_4 = *param_4 + 1;
  } while (uVar3 != (iVar4 - iVar7 & 0xffU));
  
  fVar9 = (float)VectorSignedToFloat(*param_4 + -1, (byte)(uVar1 >> 0x16) & 3);
  fVar11 = (float)VectorSignedToFloat(*(int *)(param_2 + 0x860) + -1, (byte)(uVar1 >> 0x16) & 3);
  fVar9 = (fVar9 / fVar11) * (fVar9 / fVar11); // t^2
  fVar11 = (float)VectorSignedToFloat(param_6, (byte)(uVar1 >> 0x16) & 3);
  fVar12 = (float)VectorSignedToFloat(*param_4, (byte)(uVar1 >> 0x16) & 3);
  fVar9 = fVar9 * fVar9; // t^4
  fVar9 = fVar9 * fVar9; // t^8
  fVar9 = fVar9 * fVar9; // t^16
  fVar11 = *param_3 + (fVar11 / fVar12 - *param_3) * fVar9;
  *param_3 = fVar11;
  if (*(char *)(param_2 + 0x855) != '\0') {
    *param_5 = *param_5 + (fVar11 - *param_5) * *(float *)(param_2 + 0x864) * fVar9;
  }
  param_1 = (*param_3 - *param_5) * param_1;
  *param_3 = param_1;
  if (*(char *)(param_2 + 0x854) != '\0') {
    fVar9 = *(float *)(param_2 + 0x858);
    if ((param_1 < -fVar9) || (fVar9 < param_1)) {
      *(undefined4 *)(param_2 + 0x870) = 0;
      return;
    }
    if (param_1 < 0.0) {
      param_1 = -param_1;
    }
    fVar9 = 1.0 - param_1 / fVar9;
    if (*(float *)(param_2 + 0x870) < fVar9) {
      fVar9 = *(float *)(param_2 + 0x870);
    }
    *(float *)(param_2 + 0x870) = fVar9;
    *param_3 = 0.0;
  }
  return;
}
```

---

## 5. Architectural Context & PC Port Notes `[DERIVED]`
- In the PC Port, mouse cursor input provides sub-pixel noise-free coordinates $(X, Y)$, so the $t^{16}$ resistive jitter filter can either be bypassed or preserved as an authentic option.
