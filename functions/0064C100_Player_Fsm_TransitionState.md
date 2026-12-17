# Player_Fsm_TransitionState (`0x0064C100`)

> **Address:** `0x0064C100`  
> **Subsystem:** Player (Locomotion & State Machine)  
> **Symbol:** `Player_Fsm_TransitionState` (original: `FUN_0064c100`)  
> **Status:** `done` (Verified with live Ghidra MCP decompile)  
> **Table:** `DAT_0084262C` (235 states `0x00`..`0xEA`, stride `0x1C` = 28 bytes)  
> **Calls:** `FUN_002f8510` (State context copy 0x26 bytes), `FUN_00679d40` (Pre-enter transition hook), `FUN_0067598c` (Post-enter transition hook)

---

## 1. Overview & Architecture

`[TOOL]` `Player_Fsm_TransitionState` is the master Finite State Machine (FSM) dispatcher for the active Player actor (`AcPlayer`).
It manages transitions across **235 distinct player locomotion and action states** (`0x00` to `0xEA`, total `0xEB` states).

The state descriptors are stored sequentially in a contiguous table in `.rodata` starting at VA `0x0084262C` (`DAT_0084262c`, file offset `0x75262C`).

### State Descriptor Layout (`0x1C` = 28 bytes)
Each state entry in `0x0084262C` consists of 7 32-bit words:

| Offset | Field | Purpose |
|---|---|---|
| `+0x00` | `uint32_t flags` | State properties / behavior bitmask |
| `+0x04` | `void* handler1` | Secondary event / input action callback |
| `+0x08` | `void (*on_enter)(AcPlayer*, int params)` | State entry handler |
| `+0x0C` | `uint32_t reserved0` | Padding / zero |
| `+0x10` | `void (*on_update)(AcPlayer*)` | Per-frame state tick handler |
| `+0x14` | `uint32_t reserved1` | Padding / zero |
| `+0x18` | `void (*on_exit)(AcPlayer*, uint32_t nextState, void* ctx)` | State exit handler |

---

## 2. Transition Execution Lifecycle

When switching from `oldState` (`param_1 + 0x1A9`) to `newState` (`param_2`):

1. **Context Buffer Setup:**
   - Copies previous state context parameters (`param_1 + 0x8BC`, length `0x26` = 38 bytes) to temporary buffer `DAT_00984638`.
   - If parameter block `param_3` is non-null, overrides `DAT_00984638` with caller parameters.
2. **Exit Current State:**
   - If `oldState < 0xEB`, indexes table at `0x00842644 + oldState * 0x1C` (`on_exit`).
   - Invokes `on_exit(player, newState, &DAT_00984638)`.
3. **State Variable Update:**
   - Clears transient flags: `param_1 + 0x173 &= 0xFB`, `param_1 + 0x174 &= 0xBF`.
   - Records previous state: `*(uint8_t*)(param_1 + 0x1AA) = oldState`.
   - Sets current state: `*(uint8_t*)(param_1 + 0x1A9) = newState`.
   - Stores new context parameters into `param_1 + 0x8BC` (`0x26` bytes).
   - Resets state sub-timer: `*(uint32_t*)(param_1 + 0x153C) = 0`.
4. **Transition Hook 1:**
   - Dispatches `FUN_00679d40(param_1, oldState, newState)`.
5. **Enter New State:**
   - If `newState < 0xEB`, indexes table at `0x00842634 + newState * 0x1C` (`on_enter`).
   - Invokes `on_enter(player, param_3)`.
6. **Transition Hook 2:**
   - Dispatches `FUN_0067598c(param_1, oldState, newState)`.
   - Returns status `1`.

---

## 3. Notable Verified States

| State ID | Hex | Name | on_enter | on_update | on_exit | Notes |
|---|---|---|---|---|---|---|
| 0 | `0x00` | Idle / Stand | `0x0066E200` | `0x00650D80` | `0x00652E3C` | Default ground rest state |
| 159 | `0x9F` | Tumble / Trip | `0x0065F5CC` | `0x0065546C` | `0x00657E50` | King Tut mask / Bad luck falling flat |

---

## 4. Literal Decompiled Implementation (`decompile_function`)

`[TOOL]` Verbatim Ghidra output from `0x0064C100`:

```c
undefined4 Player_Fsm_TransitionState(int param_1,uint param_2,int param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  int *piVar3;
  code *extraout_r2;
  code *extraout_r3;
  code *extraout_r3_00;
  code *extraout_r3_01;
  code *pcVar4;
  uint uVar5;
  bool bVar6;
  
  bVar1 = *(byte *)(param_1 + 0x1a9);
  uVar5 = (uint)bVar1;
  if (((DAT_0094cea4 & 1) == 0) && (iVar2 = FUN_002fe86c(&DAT_0094cea4), iVar2 != 0)) {
    DAT_00984641 = 0;
    DAT_00984643 = 0;
  }
  FUN_002f8510(&DAT_00984638,param_1 + 0x8bc,0x26);
  pcVar4 = extraout_r3;
  if (param_3 != 0) {
    FUN_002f8510(&DAT_00984638,param_3,0x26);
    pcVar4 = extraout_r3_00;
  }
  if ((int)((uint)*(byte *)(param_1 + 0x171) << 0x1a) < 0) {
    FUN_00316a3c(&DAT_00984641,9,param_4);
    pcVar4 = extraout_r3_01;
  }
  if (uVar5 < 0xeb) {
    iVar2 = uVar5 * 0x1c;
    bVar6 = (*(uint *)(&DAT_00842648 + iVar2) & 1) == 0;
    if (bVar6) {
      pcVar4 = *(code **)(&DAT_00842644 + iVar2);
    }
    piVar3 = (int *)(param_1 + ((int)*(uint *)(&DAT_00842648 + iVar2) >> 1));
    if (!bVar6) {
      pcVar4 = *(code **)(*piVar3 + *(int *)(&DAT_00842644 + iVar2));
    }
    (*pcVar4)(piVar3,param_2,&DAT_00984638);
  }
  *(byte *)(param_1 + 0x173) = *(byte *)(param_1 + 0x173) & 0xfb;
  *(byte *)(param_1 + 0x174) = *(byte *)(param_1 + 0x174) & 0xbf;
  *(byte *)(param_1 + 0x1aa) = bVar1;
  *(char *)(param_1 + 0x1a9) = (char)param_2;
  FUN_002f8510(param_1 + 0x8bc,&DAT_00984638,0x26);
  *(undefined4 *)(param_1 + 0x153c) = 0;
  FUN_00679d40(param_1,uVar5,param_2);
  if (param_2 < 0xeb) {
    bVar6 = (*(uint *)(&DAT_00842638 + param_2 * 0x1c) & 1) == 0;
    pcVar4 = extraout_r2;
    if (bVar6) {
      pcVar4 = *(code **)(&DAT_00842634 + param_2 * 0x1c);
    }
    piVar3 = (int *)(param_1 + ((int)*(uint *)(&DAT_00842638 + param_2 * 0x1c) >> 1));
    if (!bVar6) {
      pcVar4 = *(code **)(*piVar3 + *(int *)(&DAT_00842634 + param_2 * 0x1c));
    }
    (*pcVar4)(piVar3,param_3);
  }
  FUN_0067598c(param_1,uVar5,param_2);
  return 1;
}
```
