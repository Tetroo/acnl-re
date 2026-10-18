# Function: Math_Matrix4x3_MakeRotationYXZ (0x005668A4)

## 1. Metadata
- **Address:** `0x005668A4`
- **Subsystem:** `Core` (Math / 3D Transformations)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Math_Matrix4x3_MakeRotationYXZ` constructs an affine $4 \times 3$ rotation matrix from 3 Euler angles $(\theta_x, \theta_y, \theta_z)$ in extrinsic YXZ multiplication order:
$$R = R_y(\theta_y) \times R_x(\theta_x) \times R_z(\theta_z)$$
1. Initializes matrix $M$ as a pure rotation around the $Y$ axis ($R_y(\theta_y)$):
   $$M_{0,0} = \cos\theta_y, \quad M_{0,2} = \sin\theta_y, \quad M_{1,1} = 1.0, \quad M_{2,0} = -\sin\theta_y, \quad M_{2,2} = \cos\theta_y$$
2. Post-multiplies in-place by $R_x(\theta_x)$ via `Math_Matrix4x3_RotateX(param_1, param_2)`.
3. Post-multiplies in-place by $R_z(\theta_z)$ via `Math_Matrix4x3_RotateZ(param_1, param_4)`.

---

## 3. Disassembly `[TOOL]`
```arm
005668a4: e92d41f0    push {r4, r5, r6, r7, r8, lr}
005668a8: e1a04000    mov  r4, r0
005668ac: e1a07002    mov  r7, r2
005668b0: e1a05001    mov  r5, r1
005668b4: e1a00002    mov  r0, r2
005668b8: e1a06003    mov  r6, r3
005668bc: eb048e34    bl   Math_CosIdx
...
00566910: e1a00004    mov  r0, r4
00566914: e1a01005    mov  r1, r5
00566918: ebffff2d    bl   Math_Matrix4x3_RotateX ; 0x005664d4
0056691c: e1a00004    mov  r0, r4
00566920: e1a01006    mov  r1, r6
00566924: ebffff79    bl   Math_Matrix4x3_RotateZ ; 0x00566710
00566928: e8bd81f0    pop  {r4, r5, r6, r7, r8, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Math_Matrix4x3_MakeRotationYXZ(undefined4 *param_1, undefined4 param_2, undefined2 param_3, undefined4 param_4)
{
  undefined4 uVar1;
  float fVar2;
  
  uVar1 = Math_CosIdx(param_3);
  fVar2 = (float)Math_SinIdx(param_3);
  *param_1 = uVar1;
  param_1[10] = uVar1;
  param_1[8] = -fVar2;
  param_1[4] = 0;
  param_1[5] = 0x3f800000; // 1.0f
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[1] = 0;
  param_1[2] = fVar2;
  param_1[3] = 0;
  param_1[9] = 0;
  param_1[0xb] = 0;
  Math_Matrix4x3_RotateX(param_1, param_2);
  Math_Matrix4x3_RotateZ(param_1, param_4);
  return;
}
```
