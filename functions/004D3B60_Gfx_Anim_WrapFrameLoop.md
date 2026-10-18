# `Gfx_Anim_WrapFrameLoop` (0x004D3B60)

## 1. Overview
- **Subsystem:** Gfx / Animation
- **Role:** Computes cyclic frame wrapping for continuous looping animations (e.g., river water UV scrolling, ocean wave material animation).
- **Address:** `0x004D3B60`
- **Status:** `done`

## 2. Arguments & Return Value
- `param_1` (`float` / `r0`): Start frame boundary (typically `0.0f`).
- `param_2` (`float` / `r1`): End frame boundary (duration of cycle).
- `param_3` (`float` / `r2`): Desired frame time before wrapping.
- **Return Value:** Wrapped floating-point frame time clamped cyclically to `[start, end)`.

## 3. Algorithm & Behavior
1. Computes cycle duration $\Delta = \text{param\_2} - \text{param\_1}$.
2. If $\Delta \neq 0$:
   - Offsets target time: $T = \text{param\_3} - \text{param\_1}$.
   - If $T < 0$: computes floor correction via `floorf(-T / \Delta)` (`FUN_00779668`) and offsets $T \leftarrow T + (\lfloor -T / \Delta \rfloor + 1.0) \times \Delta$.
   - Computes IEEE remainder using `fmodf(T, \Delta)` (`FUN_00779704`).
   - Shifts back: $\text{Result} = \text{start} + \text{fmodf}(T, \Delta)$.
3. Returns wrapped frame time.

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
float Gfx_Anim_WrapFrameLoop(float param_1,float param_2,float param_3)

{
  float fVar1;
  
  param_2 = param_2 - param_1;
  if (param_2 != 0.0) {
    param_3 = param_3 - param_1;
    if (param_3 < 0.0) {
      fVar1 = (float)FUN_00779668(-param_3 / param_2);
      param_3 = param_3 + (fVar1 + 1.0) * param_2;
    }
    fVar1 = (float)FUN_00779704(param_3,param_2);
    param_1 = fVar1 + param_1;
  }
  return param_1;
}
```
