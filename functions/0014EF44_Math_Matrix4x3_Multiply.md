# Math_Matrix4x3_Multiply (0x0014EF44)

## Function Metadata
- **Address:** `0x0014EF44`
- **Subsystem:** `Core` / `Math`
- **Symbols:** `Math_Matrix4x3_Multiply`
- **Target Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, Title ID `0004000000198F00`)
- **Status:** `done` (Byte-exact decompilation verified)

---

## Overview
`Math_Matrix4x3_Multiply` multiplies two $4 \times 3$ affine transformation matrices ($A$ and $B$) and writes the resulting $4 \times 3$ affine matrix to the destination buffer:
$$M_{\text{out}} = A \times B$$
Each matrix is composed of 12 single-precision 32-bit IEEE 754 floating-point values (48 bytes total). The function completely unrolls the linear transformation for the three basis vectors and accumulates the affine translation component:
$$T_{\text{out}, i} = T_{A, i} + \sum_{k=0}^{2} A_{i, k} \cdot T_{B, k}$$

---

## Decompiled Implementation (Ghidra 12.1.3 MCP)
```c
/* Multiplies two 4x3 affine transformation matrices: param_1 = param_2 * param_3.
   Unrolls the 3x3 linear basis multiplication and applies affine translation accumulation. */

void Math_Matrix4x3_Multiply(float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  
  fVar1 = param_2[3];
  fVar2 = param_2[7];
  fVar3 = param_2[0xb];
  fVar4 = *param_3;
  fVar6 = param_3[1];
  fVar8 = param_3[2];
  fVar10 = param_3[3];
  fVar16 = *param_2;
  fVar21 = param_2[4];
  fVar17 = param_2[8];
  fVar22 = param_2[1];
  fVar5 = param_3[8];
  fVar7 = param_3[9];
  fVar9 = param_3[10];
  fVar11 = param_3[0xb];
  fVar18 = param_2[5];
  fVar12 = (float)*(undefined8 *)(param_3 + 4);
  fVar13 = (float)((ulonglong)*(undefined8 *)(param_3 + 4) >> 0x20);
  fVar14 = (float)*(undefined8 *)(param_3 + 6);
  fVar15 = (float)((ulonglong)*(undefined8 *)(param_3 + 6) >> 0x20);
  fVar23 = param_2[9];
  fVar19 = param_2[2];
  fVar24 = param_2[6];
  fVar20 = param_2[10];
  *param_1 = fVar4 * fVar16 + fVar12 * fVar22 + fVar5 * fVar19;
  param_1[1] = fVar6 * fVar16 + fVar13 * fVar22 + fVar7 * fVar19;
  param_1[2] = fVar8 * fVar16 + fVar14 * fVar22 + fVar9 * fVar19;
  param_1[3] = fVar1 + fVar10 * fVar16 + fVar15 * fVar22 + fVar11 * fVar19;
  param_1[4] = fVar4 * fVar21 + fVar12 * fVar18 + fVar5 * fVar24;
  param_1[5] = fVar6 * fVar21 + fVar13 * fVar18 + fVar7 * fVar24;
  param_1[6] = fVar8 * fVar21 + fVar14 * fVar18 + fVar9 * fVar24;
  param_1[7] = fVar2 + fVar10 * fVar21 + fVar15 * fVar18 + fVar11 * fVar24;
  param_1[8] = fVar4 * fVar17 + fVar12 * fVar23 + fVar5 * fVar20;
  param_1[9] = fVar6 * fVar17 + fVar13 * fVar23 + fVar7 * fVar20;
  param_1[10] = fVar8 * fVar17 + fVar14 * fVar23 + fVar9 * fVar20;
  param_1[0xb] = fVar3 + fVar10 * fVar17 + fVar15 * fVar23 + fVar11 * fVar20;
  return;
}
```

---

## Memory & Matrix Architecture
The matrix format consists of 3 rows $\times$ 4 columns (or 4 columns of 3 floats):
- Row 0 (X basis and translation): `[m00, m01, m02, tx]` indices `[0, 1, 2, 3]`
- Row 1 (Y basis and translation): `[m10, m11, m12, ty]` indices `[4, 5, 6, 7]`
- Row 2 (Z basis and translation): `[m20, m21, m22, tz]` indices `[8, 9, 10, 11]`
The implicit fourth row is always `[0, 0, 0, 1]`.
