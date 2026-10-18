# `SoundObjNpc_PlayAnimalesePhoneme` (0x002E8108)

## 1. Overview
- **Subsystem:** Audio / Animalese Speech Synthesis (`SoundObjNpc`)
- **Role:** True core execution engine for Nintendo's Animalese speech synthesizer. Triggers basic phonetic vocal audio cue `0x01000565`, performs discrete chromatic 13-semitone pitch mapping, applies character personality pitch shifting, and attenuates overlapping phonemes.
- **Address:** `0x002E8108`
- **Status:** `done`

## 2. Arguments
- `param_1` (`int*`): Pointer to `SoundObjNpc` phoneme player state buffer (`+0x74` of actor emitter).
- `param_2` (`undefined4`): Context reference parameter.
- `param_3` (`undefined4`): Priority parameter.
- `param_4` (`int`): Target channel handle.
- **Return Value:** `void`.

## 3. Algorithm & Exact 13-Semitone Musical Scale
1. Checks if phonetic playback is active: `param_1[1] != 0` and `param_1[2] != 0`.
2. Triggers phoneme SFX ID:
   `uVar3 = FUN_0071af70(DAT_0094bffc, 0x01000565)`
3. Semitone Pitch Lookup:
   When `*(char*)((int)param_1 + 9) == 0`:
   Maps character phoneme index `cVar1 = *(char*)((int)param_1 + uVar4 + 0x2A)` across **13 discrete musical semitones**:
   - `0` $\implies -5$
   - `1` $\implies -3$
   - `2` $\implies -1$
   - `3` (default) $\implies 0$
   - `4` $\implies +2$
   - `5` $\implies +4$
   - `6` $\implies +5$
   - `7` $\implies +7$
   - `8` $\implies +9$
   - `9` $\implies +11$ (`0x0B`)
   - `10` $\implies +12$ (`0x0C`, 1 Octave)
   - `11` $\implies +14$ (`0x0E`)
   - `12` $\implies +16$ (`0x10`)
4. Pitch Shifting Formula:
   Applies base pitch offset:
   $$\text{pitch\_offset} = \text{semitone} - 9$$
   Dispatches pitch modifier to audio hardware channel via `FUN_004c6558(channel, 0, (int)(sVar5 - 9))`.
5. Phoneme Overlap Attenuation:
   - First phoneme: $\text{volume} = 1.0 \times \text{base\_vol}$.
   - Subsequent overlapping phonemes (`uVar3 != 0`): $\text{volume} = 0.7 \times \text{base\_vol}$ (30% reduction to prevent digital clipping).

## 4. Decompiled Implementation (Ghidra 12.1.3)
```c
void SoundObjNpc_PlayAnimalesePhoneme
               (int *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  short sVar5;
  float fVar6;
  int local_28;
  
  if ((int *)param_1[1] == (int *)0x0) {
    return;
  }
  if ((char)param_1[2] == '\0') {
    if (param_1[6] != 0) {
      param_1[6] = 0;
      *(undefined1 *)((int)param_1 + 0x36) = 1;
      param_1[0xe] = 0;
      return;
    }
    if ((uint)param_1[0xe] < 0x78) {
      param_1[0xe] = param_1[0xe] + 1;
    }
    else {
      *(undefined1 *)((int)param_1 + 0x36) = 0;
    }
    return;
  }
  local_28 = param_4;
  (**(code **)(*(int *)param_1[1] + 0x14))();
  if ((param_1[6] == 0) && (FUN_002e7e08(param_1), *(char *)((int)param_1 + 0x3d) != '\0')) {
    iVar2 = FUN_002ff788(3);
    param_1[0x10] = iVar2 << 1;
  }
  uVar3 = FUN_0071af70(DAT_0094bffc,0x1000565);
  if (((char)param_1[5] != '\0') && (uVar4 = param_1[4], uVar4 < *(byte *)((int)param_1 + 0x15))) {
    if (*(char *)((int)param_1 + 9) == '\0') {
      cVar1 = *(char *)((int)param_1 + uVar4 + 0x2a);
      if (cVar1 == -1) goto LAB_002e8308;
      switch(cVar1) {
      case '\0':
        sVar5 = -5;
        break;
      case '\x01':
        sVar5 = -3;
        break;
      case '\x02':
        sVar5 = -1;
        break;
      default:
        sVar5 = 0;
        break;
      case '\x04':
        sVar5 = 2;
        break;
      case '\x05':
        sVar5 = 4;
        break;
      case '\x06':
        sVar5 = 5;
        break;
      case '\a':
        sVar5 = 7;
        break;
      case '\b':
        sVar5 = 9;
        break;
      case '\t':
        sVar5 = 0xb;
        break;
      case '\n':
        sVar5 = 0xc;
        break;
      case '\v':
        sVar5 = 0xe;
        break;
      case '\f':
        sVar5 = 0x10;
      }
    }
    else {
      uVar4 = (uint)*(byte *)(param_1[6] + uVar4);
      if (uVar4 < 0xd) {
        sVar5 = *(short *)(&DAT_0083995a + uVar4 * 2);
      }
      else {
        if (uVar4 != 0xd) goto LAB_002e8308;
        iVar2 = FUN_002ff788(6);
        sVar5 = *(short *)(&UNK_00839974 + iVar2 * 2);
      }
    }
    if ((sVar5 != 100) && (uVar3 < 2)) {
      FUN_006b0dd0(DAT_0094c080,param_1,0x1000565);
      if (*param_1 != 0) {
        *(undefined4 *)(*param_1 + 0xd4) = 0xbe4ccccd;
      }
      FUN_004c2374(&local_28,param_1);
      if (local_28 != 0) {
        FUN_004c6558(local_28,0,(int)(short)(sVar5 + -9));
      }
      FUN_002a3250(DAT_0094bffc,0x1000565,8);
      FUN_00130efc(&local_28);
    }
  }
LAB_002e8308:
  if (0 < param_1[0x10]) {
    param_1[0x10] = param_1[0x10] + -1;
    goto LAB_002e8374;
  }
  iVar2 = param_1[3];
  param_1[3] = iVar2 + 1U;
  if (iVar2 + 1U < param_1[4] * 8 + 8U) {
    *(undefined1 *)(param_1 + 5) = 0;
LAB_002e8358:
    *(undefined1 *)(param_1 + 0xf) = 0;
  }
  else {
    uVar4 = param_1[4] + 1;
    *(undefined1 *)(param_1 + 5) = 1;
    param_1[4] = uVar4;
    if ((uVar4 & 3) != 0) goto LAB_002e8358;
    *(undefined1 *)(param_1 + 0xf) = 1;
  }
  if (*(byte *)((int)param_1 + 0x15) + 2 <= (uint)param_1[4]) {
    FUN_002e7e08(param_1);
  }
LAB_002e8374:
  if (uVar3 == 0) {
    iVar2 = *param_1;
    fVar6 = *(float *)(param_1[1] + 0x1c);
  }
  else {
    iVar2 = *param_1;
    fVar6 = *(float *)(param_1[1] + 0x1c) * 0.7;
  }
  if (iVar2 != 0) {
    FUN_004c4168(fVar6,iVar2,0);
  }
  if (*param_1 != 0) {
    *(undefined4 *)(*param_1 + 0xcc) = *(undefined4 *)(param_1[1] + 0x20);
  }
  if (*param_1 != 0) {
    *(undefined4 *)(*param_1 + 0xe8) = *(undefined4 *)(param_1[1] + 0x24);
  }
  *(undefined1 *)(param_1 + 2) = 0;
  return;
}
```
