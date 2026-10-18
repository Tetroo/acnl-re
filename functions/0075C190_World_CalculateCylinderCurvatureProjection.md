# 0075C190 — World_CalculateCylinderCurvatureProjection & Rolling Log Horizon Engine

> [!NOTE]
> **Subsystem:** World / Graphics & Curvature Engine  
> **Status:** `done` (100% verified against disassembly & decompiler)  
> **Target Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)  
> **Entry Point:** `0x0075C190`  
> **Related Functions:**  
> - `0x0075C310` (`World_CalculateCylinderCurvatureProjection_Origin`)  
> - `0x0052D244` (`World_ApplyCylinderCurvatureToActor`)  
> - `0x0052CE50` (`World_ApplyCylinderCurvatureFixedCamera`)  
> - `0x0060B60C` (`World_GetCylinderCurvatureParameters`)  
> - `0x001F4FF0` (`Actor_AcObjectBase_ApplyWorldCurvature`)  
> - `0x001F4B94` (`Actor_AcObjectBase_UpdatePhysics`)  
> - `0x001F4EBC` (`Actor_AcObjectBase_BuildWorldMatrix`)  

---

## 1. Overview & Mathematical Ground Truth [DERIVED & TOOL]

*Animal Crossing: New Leaf* implements its iconic "rolling log" cylindrical world curvature using exact trigonometric functions on both CPU (for actor collision, camera alignment, and shadow casting) and GPU (via vertex shader deformation).

### Formula
Given planar world coordinates $(X, Y, Z)$ and cylinder curvature parameters from `DAT_009AA614`:
- Cylinder Radius: $R = \text{param\_1}[0]$
- Angular Scale Factor: $S_{\text{deg}} = \text{param\_1}[1]$
- Camera Z Offset: $Z_{\text{cam}} = \text{param\_4}[8] - \text{param\_1}[6]$
- Binary Angle Conversion Constant: $K = 182.04445f = \frac{65536}{360^\circ}$

The engine calculates the curvature angle $\theta$ (in 16-bit binary angle format):
$$\theta = \left( S_{\text{deg}} \cdot (Z - Z_{\text{correction}}) \cdot 182.04445 \right) \pmod{65536}$$

The transformed curved coordinates $(X', Y', Z')$ are then:
$$X' = X$$
$$Y' = (Y + R) \cdot \cos(\theta)$$
$$Z' = (Y + R) \cdot \sin(\theta)$$

The pitch angle $\theta$ is also returned by the function and stored in `actor->pitchAngle (+0x8A)`. This angle is directly used by `Math_Matrix4x3_RotateX` in `Actor_AcObjectBase_BuildWorldMatrix` (`0x001F4EBC`) so actor models tilt realistically as they traverse the curved surface of the world!

---

## 2. Decompiled Implementation [TOOL]

### `World_CalculateCylinderCurvatureProjection` (`0x0075C190`)

```c
uint World_CalculateCylinderCurvatureProjection(
    float *curveParams,
    float *outCurvedPos,
    const float *inPlanarPos,
    int cameraContext)
{
  float deltaZ;
  uint angleIdx;
  float correctionZ;
  float planarZ;
  float planarYWithRadius;
  
  correctionZ = 0.0f;
  deltaZ = *(float *)(cameraContext + 8) - curveParams[6];
  planarZ = inPlanarPos[2];
  planarYWithRadius = inPlanarPos[1] + curveParams[0]; // Y + R
  
  if (planarZ <= deltaZ) {
    deltaZ = planarZ - deltaZ;
    if (deltaZ <= 0.0f) {
      deltaZ = -deltaZ;
    }
    correctionZ = curveParams[8] * curveParams[2] * deltaZ;
    planarYWithRadius = planarYWithRadius - curveParams[7] * curveParams[2] * deltaZ;
  }
  
  // Angle conversion: S_deg * (Z - Z_corr) * (65536 / 360)
  angleIdx = (uint)(curveParams[1] * (planarZ - correctionZ) * 182.04445f);
  
  // X is invariant
  outCurvedPos[0] = inPlanarPos[0];
  
  // Y' = (Y + R) * cos(theta)
  float cosVal = (float)Math_CosIdx(angleIdx & 0xFFFF);
  outCurvedPos[1] = cosVal * planarYWithRadius;
  
  // Z' = (Y + R) * sin(theta)
  float sinVal = (float)Math_SinIdx(angleIdx & 0xFFFF);
  outCurvedPos[2] = sinVal * planarYWithRadius;
  
  return angleIdx & 0xFFFF; // Returns pitch angle for actor rotation
}
```

### `World_CalculateCylinderCurvatureProjection_Origin` (`0x0075C310`)

```c
uint World_CalculateCylinderCurvatureProjection_Origin(
    float *curveParams,
    float *outCurvedPos,
    const float *inPlanarPos)
{
  float planarY = inPlanarPos[1];
  float radius = curveParams[0];
  
  uint angleIdx = (uint)(curveParams[1] * inPlanarPos[2] * 182.04445f);
  
  outCurvedPos[0] = inPlanarPos[0];
  
  float cosVal = (float)Math_CosIdx(angleIdx & 0xFFFF);
  outCurvedPos[1] = cosVal * (planarY + radius);
  
  float sinVal = (float)Math_SinIdx(angleIdx & 0xFFFF);
  outCurvedPos[2] = sinVal * (planarY + radius);
  
  return angleIdx & 0xFFFF;
}
```

---

## 3. Actor Curvature Dispatch Flow (`AcObjectBase`)

```mermaid
flowchart TD
    Tick["Actor_AcObjectBase_Tick (0x001F4DE8)"] --> Physics["Actor_AcObjectBase_UpdatePhysics (0x001F4B94)"]
    Physics --> Velocity["Actor_AcObjectBase_UpdateVelocityFromFacing (0x001F4A90)"]
    Physics --> Ground["Town_SampleFlatGroundHeight"]
    Physics --> Curvature["Actor_AcObjectBase_ApplyWorldCurvature (0x001F4FF0)"]
    Curvature --> Dispatch["World_ApplyCylinderCurvatureToActor (0x0052D244)"]
    Dispatch --> CheckState{"Outdoor Town?"}
    CheckState -- Yes --> CalcCurve["World_CalculateCylinderCurvatureProjection (0x0075C190)"]
    CheckState -- No (Indoor) --> PassThrough["Identity Copy (Y'=Y, Z'=Z, Angle=0)"]
    CalcCurve --> StoreAngle["Store angle in actor->pitchAngle (+0x8A)"]
    Physics --> Visibility["Actor_AcObjectBase_UpdateVisibility (0x001F3CE4)"]
    Physics --> Matrix["Actor_AcObjectBase_BuildWorldMatrix (0x001F4EBC)"]
    Matrix --> RotatePitch["Math_Matrix4x3_RotateX(matrix, pitchAngle)"]
```
