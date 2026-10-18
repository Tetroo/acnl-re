# `Audio_Bgm_CalculateCrossfadeFrames` (0x00588BEC)

## 1. Overview
- **Subsystem:** Audio / BGM Manager
- **Role:** Calculates the crossfade transition duration (in 30 fps frames) between background music themes. On the 59th minute of every hour, it calculates the remaining time until the top of the next hour to seamlessly fade out the current hourly BGM and fade in the next hourly BGM.
- **Address:** `0x00588BEC`
- **Status:** `done`

## 2. Arguments
- None (queries global time singleton via `GetTimeSingletonPrimary()` at `0x0056965C`).
- **Return Value:** `int`: Number of frames for crossfade transition at 30 fps.

## 3. Algorithm & Exact Math
1. Fetches current time record from `GetTimeSingletonPrimary() + 8`.
2. Checks current minute byte `(char)iVar1`:
   - Decimal `59` (`';'` / `0x3B`):
     - Calculates remaining milliseconds in the hour:
       $$\text{rem\_ms} = 60000 - (\text{seconds} + 5) \times 1000 - \text{ms\_part}$$
     - Converts to 30 fps video frames:
       $$\text{frames} = \frac{\text{rem\_ms} \times 30}{1000}$$
     - Clamps negative values to `0`.
   - Any other minute:
     - Returns default fixed crossfade duration of `20` frames (`0x14` = 0.667 seconds).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
int Audio_Bgm_CalculateCrossfadeFrames(void)

{
  int iVar1;
  
  iVar1 = GetTimeSingletonPrimary();
  iVar1 = *(int *)(iVar1 + 8);
  if ((char)iVar1 == ';') {
    iVar1 = ((((iVar1 << 0x10) >> 0x18) + 5) * -1000 - (iVar1 >> 0x10)) + 60000;
    if (iVar1 * 0x1e < -999) {
      iVar1 = 0;
    }
    else {
      iVar1 = (iVar1 * 0x1e) / 1000;
    }
  }
  else {
    iVar1 = 0x14;
  }
  return iVar1;
}
```
