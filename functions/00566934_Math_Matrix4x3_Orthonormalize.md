# Function: Math_Matrix4x3_Orthonormalize (0x00566934)

## 1. Metadata
- **Address:** `0x00566934`
- **Subsystem:** `Core` (Math / Linear Algebra)
- **Status:** `done`
- **Source Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Welcome amiibo, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

---

## 2. Description & Summary
`Math_Matrix4x3_Orthonormalize` applies the classic Gram-Schmidt orthonormalization process to the 3 basis column vectors of an affine $4 \times 3$ transformation matrix.
Given input columns $A = \text{param\_2}$ and $B = \text{param\_3}$:
1. Normalizes column vector $A$ to unit length:
   $$\hat{A} = \frac{A}{\|A\|} \quad (\text{via } \text{Math\_Vector3\_Normalize})$$
2. Computes the mutually perpendicular third axis $C$ via cross product:
   $$\hat{C} = \frac{\hat{A} \times B}{\|\hat{A} \times B\|} \quad (\text{via } \text{Math\_Vector3\_CrossProduct})$$
3. Recomputes column $B$ perpendicular to $\hat{C}$ and $\hat{A}$:
   $$\hat{B} = \hat{C} \times \hat{A}$$
4. Re-writes all 3 orthonormal column basis vectors back into the matrix memory:
   - Primary column: $\text{param\_2} \leftarrow \hat{A}$
   - Secondary column: $\text{param\_3} \leftarrow \hat{B}$
   - Remaining third column: $(3 - \text{param\_2} - \text{param\_3}) \leftarrow \hat{C}$

This guarantees that floating-point drift does not shear or distort 3D models and cameras over extended gameplay sessions.

---

## 3. Disassembly `[TOOL]`
```arm
00566934: e92d41f0    push {r4, r5, r6, r7, r8, lr}
00566938: e1a06000    mov  r6, r0
0056693c: e1a07001    mov  r7, r1
00566940: e1a08002    mov  r8, r2
00566944: e0804107    add  r4, r0, r7, lsl #2
00566948: e24dd040    sub  sp, sp, #0x40
...
0056697c: ebef22e3    bl   Math_Vector3_Normalize ; 0x0014f510
0056698c: ebef22f1    bl   Math_Vector3_CrossProduct ; 0x0014f558
...
005669bc: e28dd040    add  sp, sp, #0x40
005669c0: e8bd81f0    pop  {r4, r5, r6, r7, r8, pc}
```

---

## 4. Decompiled Implementation `[TOOL]`
```c
void Math_Matrix4x3_Orthonormalize(int param_1, int param_2, int param_3)
{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  puVar2 = (undefined4 *)(param_1 + param_2 * 4);
  local_3c = *puVar2;
  local_38 = puVar2[4];
  local_34 = puVar2[8];
  
  puVar3 = (undefined4 *)(param_1 + param_3 * 4);
  local_50 = *puVar3;
  local_4c = puVar3[4];
  local_48 = puVar3[8];
  
  // 1. Normalize Vector A
  Math_Vector3_Normalize(&local_3c);
  
  // 2. Cross Product C = A x B
  Math_Vector3_CrossProduct(&local_24, &local_3c, &local_50);
  local_30 = local_24;
  local_2c = uStack_20;
  local_28 = uStack_1c;
  Math_Vector3_Normalize(&local_30);
  
  // 3. Recompute B = C x A
  Math_Vector3_CrossProduct(&local_24, &local_30, &local_3c);
  local_50 = local_24;
  local_4c = uStack_20;
  local_48 = uStack_1c;
  Math_Vector3_Normalize(&local_50);
  
  // 4. Store Orthonormal Basis
  *puVar2 = local_3c;
  puVar2[4] = local_38;
  puVar2[8] = local_34;
  
  *puVar3 = local_50;
  puVar3[4] = local_4c;
  puVar3[8] = local_48;
  
  puVar1 = (undefined4 *)(param_1 + ((3 - param_2) - param_3) * 4);
  *puVar1 = local_30;
  puVar1[4] = local_2c;
  puVar1[8] = local_28;
  return;
}
```
