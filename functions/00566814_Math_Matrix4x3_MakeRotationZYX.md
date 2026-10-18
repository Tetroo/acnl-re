# Function: Math_Matrix4x3_MakeRotationZYX (0x00566814)

## 1. Metadata
- **Address:** `0x00566814`
- **Subsystem:** `Core` (Math / 3D Transformations)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Math_Matrix4x3_MakeRotationZYX` constructs an affine $4 \times 3$ rotation matrix from 3 Euler angles $(\theta_x, \theta_y, \theta_z)$ in extrinsic ZYX multiplication order:
$$R = R_x(\theta_x) \times R_y(\theta_y) \times R_z(\theta_z)$$
1. Initializes matrix $M$ as a pure rotation around the $Z$ axis ($R_z(\theta_z)$):
   $$M_{0,0} = \cos\theta_z, \quad M_{0,1} = -\sin\theta_z, \quad M_{1,0} = \sin\theta_z, \quad M_{1,1} = \cos\theta_z, \quad M_{2,2} = 1.0$$
2. Post-multiplies in-place by $R_y(\theta_y)$ via `Math_Matrix4x3_RotateY(param_1, param_3)`.
3. Post-multiplies in-place by $R_x(\theta_x)$ via `Math_Matrix4x3_RotateX(param_1, param_2)`.

---

## 3. Disassembly `[TOOL]`
```arm
00566814: e92d41f0    push {r4, r5, r6, r7, r8, lr}
00566818: e1a04000    mov  r4, r0
0056681c: e1a06002    mov  r6, r2
00566820: e1a05001    mov  r5, r1
00566824: e1a00003    mov  r0, r3
00566828: e1a07003    mov  r7, r3
0056682c: eb048e58    bl   Math_CosIdx
...
00566880: e1a00004    mov  r0, r4
00566884: e1a01006    mov  r1, r6
00566888: ebffff52    bl   Math_Matrix4x3_RotateY ; 0x005665d8
0056688c: e1a00004    mov  r0, r4
00566890: e1a01005    mov  r1, r5
00566894: ebffff0e    bl   Math_Matrix4x3_RotateX ; 0x005664d4
00566898: e8bd81f0    pop  {r4, r5, r6, r7, r8, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Math_Matrix4x3_MakeRotationZYX(undefined4 *param_1, undefined4 param_2, undefined4 param_3, undefined2 param_4)
{
  undefined4 uVar1;
  float fVar2;
  
  uVar1 = Math_CosIdx(param_4);
  fVar2 = (float)Math_SinIdx(param_4);
  param_1[4] = fVar2;
  *param_1 = uVar1;
  param_1[5] = uVar1;
  param_1[1] = -fVar2;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0x3f800000; // 1.0f
  param_1[0xb] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  Math_Matrix4x3_RotateY(param_1, param_3);
  Math_Matrix4x3_RotateX(param_1, param_2);
  return;
}
```
