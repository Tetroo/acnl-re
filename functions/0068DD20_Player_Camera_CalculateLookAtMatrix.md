# `Player_Camera_CalculateLookAtMatrix` (0x0068DD20)

## 1. Overview
- **Subsystem:** Player / Camera
- **Role:** Master camera LookAt view matrix generator in the ACNL engine. Computes the camera transformation matrix from eye and target positions, incorporates pitch/yaw rotations, and dispatches cylinder curvature projection.
- **Address:** `0x0068DD20`
- **Status:** `done`

## 2. Arguments & Structures
- `param_1` (`undefined4`): Context handle.
- `param_2` (`undefined4`): Viewport handle.
- `param_3` (`float*`): Output pointer to 12-element (`4x3` / `3x4`) camera view matrix.
- `param_4` (`int`): Camera state object:
  - `+0x1C` (`short`): Camera pitch angle (rotates Up vector around X).
  - `+0x1E` (`short`): Camera yaw angle (rotates Up vector around Y).
  - `+0x24` (`Vector3`): Camera LookAt Target $(x, y, z)$.
  - `+0x30` (`Vector3`): Camera Eye Position $(x, y, z)$.
- `param_5` (`int`): Curvature flag (non-zero activates `World_ApplyCylinderCurvatureToActor`).

## 3. Mathematical Algorithm
1. **Initial Up Vector:**
   $$\mathbf{up}_0 = (0.0, 1.0, 0.0)$$
   Rotated by pitch $\theta_x = -*(short*)(param\_4 + 0x1C)$ via `FUN_0056922c`.
   Rotated by yaw $\theta_y = *(short*)(param\_4 + 0x1E)$ via `FUN_0056927c`.
2. **Normalized Forward Vector $\mathbf{f}$:**
   $$\mathbf{f} = \frac{\mathbf{p}_{\text{eye}} - \mathbf{p}_{\text{target}}}{\|\mathbf{p}_{\text{eye}} - \mathbf{p}_{\text{target}}\|}$$
3. **Normalized Right Vector $\mathbf{s}$:**
   $$\mathbf{s} = \frac{\mathbf{up} \times \mathbf{f}}{\|\mathbf{up} \times \mathbf{f}\|}$$
4. **True Up Vector $\mathbf{u}$:**
   $$\mathbf{u} = \mathbf{f} \times \mathbf{s}$$
5. **View Matrix Packing into `param_3`:**
   $$\mathbf{M} = \begin{pmatrix}
   s_x & s_y & s_z & -(\mathbf{p}_{\text{eye}} \cdot \mathbf{s}) \\
   u_x & u_y & u_z & -(\mathbf{p}_{\text{eye}} \cdot \mathbf{u}) \\
   f_x & f_y & f_z & -(\mathbf{p}_{\text{eye}} \cdot \mathbf{f})
   \end{pmatrix}$$
6. **Cylinder Curvature Dispatch:**
   If `param_5 != 0`, calls `World_ApplyCylinderCurvatureToActor(auStack_5c)` and `World_ApplyCylinderCurvatureToActor(auStack_5c, param_4 + 0x24)`.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void Player_Camera_CalculateLookAtMatrix(undefined4 param_1,undefined4 param_2,float *param_3,int param_4,int param_5)

{
  short sVar1;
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
  undefined1 auStack_5c [44];
  float local_30;
  float local_2c;
  float local_28;
  
  local_30 = 0.0;
  local_2c = 1.0;
  local_28 = 0.0;
  FUN_0056922c(&local_30,-*(short *)(param_4 + 0x1c));
  FUN_0056927c(&local_30,*(undefined2 *)(param_4 + 0x1e));
  fVar8 = *(float *)(param_4 + 0x30);
  fVar9 = *(float *)(param_4 + 0x34);
  fVar10 = *(float *)(param_4 + 0x38);
  fVar5 = fVar8 - *(float *)(param_4 + 0x24);
  fVar3 = fVar9 - *(float *)(param_4 + 0x28);
  fVar2 = fVar10 - *(float *)(param_4 + 0x2c);
  fVar4 = 1.0 / SQRT(fVar5 * fVar5 + fVar3 * fVar3 + fVar2 * fVar2);
  fVar2 = fVar2 * fVar4;
  fVar5 = fVar5 * fVar4;
  fVar3 = fVar3 * fVar4;
  fVar7 = local_2c * fVar2 - local_28 * fVar3;
  fVar6 = local_28 * fVar5 - local_30 * fVar2;
  fVar4 = local_30 * fVar3 - local_2c * fVar5;
  fVar11 = 1.0 / SQRT(fVar7 * fVar7 + fVar6 * fVar6 + fVar4 * fVar4);
  fVar4 = fVar4 * fVar11;
  fVar7 = fVar7 * fVar11;
  fVar6 = fVar6 * fVar11;
  *param_3 = fVar7;
  param_3[1] = fVar6;
  param_3[2] = fVar4;
  fVar13 = fVar3 * fVar4 - fVar2 * fVar6;
  fVar11 = fVar2 * fVar7 - fVar5 * fVar4;
  fVar12 = fVar5 * fVar6 - fVar3 * fVar7;
  param_3[4] = fVar13;
  param_3[3] = -(fVar8 * fVar7 + fVar9 * fVar6 + fVar10 * fVar4);
  param_3[7] = -(fVar8 * fVar13 + fVar9 * fVar11 + fVar10 * fVar12);
  param_3[0xb] = -(fVar8 * fVar5 + fVar9 * fVar3 + fVar10 * fVar2);
  param_3[8] = fVar5;
  param_3[9] = fVar3;
  param_3[10] = fVar2;
  param_3[5] = fVar11;
  param_3[6] = fVar12;
  if (param_5 != 0) {
    sVar1 = World_ApplyCylinderCurvatureToActor(auStack_5c);
    FUN_004ed308(param_2,auStack_5c);
    World_ApplyCylinderCurvatureToActor(auStack_5c,param_4 + 0x24);
    FUN_004f0e9c(param_2,auStack_5c,(int)-*(short *)(param_4 + 0x1c),(int)*(short *)(param_4 + 0x1e)
                 ,(int)sVar1);
    return;
  }
  FUN_004ed308(param_2,param_4 + 0x30);
  FUN_004f0e9c(param_2,param_4 + 0x24,(int)-*(short *)(param_4 + 0x1c),
               (int)*(short *)(param_4 + 0x1e),0);
  return;
}
```
