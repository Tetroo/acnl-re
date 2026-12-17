# `Player_DispatchToolUseAction` (`0x00669710`)

- **Address:** `0x00669710`
- **Subsystem:** `Player`
- **Status:** `done`
- **Binary:** `exefs.elf` (EUR Multi5, SHA-256 `43b71edf0ecec4439267e0810f687309b711ad91b0bc9d4bbaecf3df75c3e189`)

## Summary

Master tool-use dispatcher invoked when the player activates their equipped hand item (`param_2`). Validates equippability via `FUN_00769a88`, queries [`Item_GetEquipSubtype`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x003117E8`), and dispatches to the corresponding Player FSM state via [`Player_TryToolFsmTransition`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) (`0x006812E4`) or specialized tool handlers. `[TOOL]`

## Verified Subtype-to-FSM Mapping `[TOOL]`

| `Item_GetEquipSubtype` | Tool | Target FSM State / Handler |
|---|---|---|
| `2` | Axe | FSM `0x55` (`Player_TryToolFsmTransition`) |
| `5` | Shovel | FSM `0x49` (`Player_State_ShovelSwing_*`) |
| `6` | Watering Can | FSM `0x6C` (`Player_Fsm_TransitionState`) |
| `7` | Dandelion | FSM `0x90` |
| `8` | Umbrella | `FUN_006827cc` |
| `9` | Tool subtype 9 | `FUN_006886f4` |
| `10` (`0x0A`) | Slingshot | FSM `0xA0` |
| `0x0B` | Tool subtype 0x0B | `FUN_00672adc` |
| `0x0C` | Tool subtype 0x0C | `FUN_0066eddc` |
| `0x0D` | Tool subtype 0x0D | FSM `0x8F` |
| `0x0F` | Tool subtype 0x0F | FSM `0x98` |
| `0x10` | Drink / Coffee | FSM `0xC3` |
| `0x11` | Tool subtype 0x11 | FSM `0x91` |
| `0x12..0x14` | Tool subtypes 0x12..0x14 | FSM `0xCE`, `0xCF`, `0xD0` |

> Note: Helper routines `FUN_00769a88`, `FUN_006827cc`, `FUN_006886f4`, `FUN_00672adc`, and `FUN_0066eddc` have not been individually reversed yet.

## Decompiled Implementation

```c
/* [TOOL] Master tool-use dispatcher by Item_GetEquipSubtype (0x003117E8): 2=Axe(0x55),
   5=Shovel(0x49), 6=Can(0x6C), 7=Dandelion(0x90), 8=Umbrella, 10=Slingshot(0xA0), 0x10=Drink(0xC3),
   etc. */

undefined4
Player_DispatchToolUseAction(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  iVar1 = FUN_00769a88(param_2);
  if (iVar1 == 0) {
    return 0;
  }
  uVar2 = Item_GetEquipSubtype(param_2);
  switch(uVar2) {
  case 2:
    iVar1 = Player_TryToolFsmTransition(param_1,0x55,2,param_3);
    break;
  default:
    goto switchD_00669740_caseD_3;
  case 5:
    iVar1 = Player_TryToolFsmTransition(param_1,0x49,5,param_3);
    break;
  case 6:
    if (-1 < (int)((uint)*(byte *)(param_1 + 0x172) << 0x1e)) {
      FUN_0070d5c4(param_1 + 0x1b4);
    }
    iVar1 = Item_GetEquipSubtype();
    if (iVar1 != 6) {
      return 0;
    }
    if (param_3 != 0) {
      return 1;
    }
    iVar1 = Player_Fsm_TransitionState(param_1,0x6c,0);
    break;
  case 7:
    iVar1 = Player_TryToolFsmTransition(param_1,0x90,7,param_3);
    break;
  case 8:
    iVar1 = FUN_006827cc(param_1,param_3);
    break;
  case 9:
    iVar1 = FUN_006886f4(param_1,param_3);
    break;
  case 10:
    iVar1 = Player_TryToolFsmTransition(param_1,0xa0,10,param_3);
    break;
  case 0xb:
    if ((int)((uint)*(byte *)(param_1 + 0x172) << 0x1e) < 0) {
      puVar3 = &DAT_0095afdc;
    }
    else {
      puVar3 = (undefined *)FUN_0070d5c4();
    }
    FUN_002fc9c4(&uStack_18,puVar3);
    iVar1 = Item_GetEquipSubtype(&uStack_18);
    if (iVar1 != 0xb) {
      return 0;
    }
    if (param_3 != 0) {
      return 1;
    }
    iVar1 = FUN_00672adc(param_1,&uStack_18);
    break;
  case 0xc:
    if ((int)((uint)*(byte *)(param_1 + 0x172) << 0x1e) < 0) {
      puVar3 = &DAT_0095afdc;
    }
    else {
      puVar3 = (undefined *)FUN_0070d5c4();
    }
    FUN_002fc9c4(&uStack_18,puVar3);
    iVar1 = Item_GetEquipSubtype(&uStack_18);
    if (iVar1 != 0xc) {
      return 0;
    }
    if (param_3 != 0) {
      return 1;
    }
    iVar1 = FUN_0066eddc(param_1,0);
    break;
  case 0xd:
    iVar1 = Player_TryToolFsmTransition(param_1,0x8f,0xd,param_3);
    break;
  case 0xf:
    iVar1 = Player_TryToolFsmTransition(param_1,0x98,0xf,param_3);
    break;
  case 0x10:
    iVar1 = Player_TryToolFsmTransition(param_1,0xc3,0x10,param_3);
    break;
  case 0x11:
    iVar1 = Player_TryToolFsmTransition(param_1,0x91,0x11,param_3);
    break;
  case 0x12:
    iVar1 = Player_TryToolFsmTransition(param_1,0xce,0x12,param_3);
    break;
  case 0x13:
    iVar1 = Player_TryToolFsmTransition(param_1,0xcf,0x13,param_3);
    break;
  case 0x14:
    iVar1 = Player_TryToolFsmTransition(param_1,0xd0,0x14,param_3);
  }
  if (iVar1 != 0) {
    return 1;
  }
switchD_00669740_caseD_3:
  return 0;
}
```
