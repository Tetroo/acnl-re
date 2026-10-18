# Core_Math_Matrix4x3_Rotate (0x005664D4, 0x005665D8, 0x00566710)

## Overview

In *Animal Crossing: New Leaf — Welcome amiibo*, 3D object rotation matrices are generated using 16-bit angular indices and 4x3 affine transformation matrices. These functions are invoked by `AcObjectBase_BuildWorldTransformMatrix` (`0x001F4EBC`) to orient entities in the cylinder terrain.

---

## Addresses

| Function | Virtual Address | File Offset | Description |
|---|---|---|---|
| `Math_Matrix4x3_RotateX` | `0x005664D4` | `0x004764D4` | Rotate 4x3 matrix around X-axis |
| `Math_Matrix4x3_RotateY` | `0x005665D8` | `0x004765D8` | Rotate 4x3 matrix around Y-axis |
| `Math_Matrix4x3_RotateZ` | `0x00566710` | `0x00476710` | Rotate 4x3 matrix around Z-axis |
| `Math_CosIdx` | `0x0047CF7C` | `0x0038CF7C` | 16-bit angle index to cosine |
| `Math_SinIdx` | `0x0047CFB4` | `0x0038CFB4` | 16-bit angle index to sine |
| `Math_Matrix4x3_Multiply` | `0x0014EF44` | `0x0005EF44` | 4x3 affine matrix product |

---

## Literal Decompiled Implementation (0x005664D4)

```c
void Math_Matrix4x3_RotateX(undefined4 param_1, short param_2)
{
  undefined4 uVar1;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  float local_30;
  undefined4 local_2c;
  undefined4 local_28;
  float local_24;
  undefined4 local_20;
  undefined4 local_1c;
  
  if (param_2 != 0) {
    uVar1 = Math_CosIdx(param_2);
    local_24 = (float)Math_SinIdx(param_2);
    local_48 = 0x3f800000;
    local_30 = -local_24;
    local_44 = 0;
    local_40 = 0;
    local_3c = 0;
    local_38 = 0;
    local_2c = 0;
    local_28 = 0;
    local_1c = 0;
    local_34 = uVar1;
    local_20 = uVar1;
    Math_Matrix4x3_Multiply(param_1, param_1, &local_48);
  }
  return;
}
```

---

## Mathematical Formulation

For an angle index $\theta$:
$$\cos = \text{Math\_CosIdx}(\theta), \quad \sin = \text{Math\_SinIdx}(\theta)$$

$$\mathbf{R}_x = \begin{bmatrix} 1 & 0 & 0 \\ 0 & \cos & -\sin \\ 0 & \sin & \cos \end{bmatrix}$$

The input 4x3 affine transform matrix $\mathbf{M}$ is post-multiplied:
$$\mathbf{M}' = \mathbf{M} \times \mathbf{R}_x$$
