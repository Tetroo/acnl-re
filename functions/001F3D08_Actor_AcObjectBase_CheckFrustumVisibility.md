# 001F3D08 — Actor_AcObjectBase_CheckFrustumVisibility & Frustum Culling Engine

> [!NOTE]
> **Subsystem:** Actor / Camera & Visibility System  
> **Status:** `done` (100% verified against disassembly & decompiler)  
> **Target Binary:** `tools/ctr-elf/output/exefs.elf` (EUR Multi5, Title ID `0004000000198F00`)  
> **Entry Point:** `0x001F3D08`  
> **Related Functions:**  
> - `0x001F3CE4` (`Actor_AcObjectBase_UpdateVisibility`)  
> - `0x001F4B0C` (`Actor_AcObjectBase_Draw`)  
> - `0x005B3CEC` (`Core_CheckStateHasPlayerRelativeCulling`)  
> - `0x005C1D38` (`Player_GetPlayerPosition`)  
> - `0x005C2428` (`Player_GetPlayerActorPointer`)  
> - `0x00306038` (`Player_GetActivePlayerIndex`)  
> - `0x00743CFC` (`Camera_CheckFrustumIntersection`)  

---

## 1. Overview & Architecture

Every entity in *Animal Crossing: New Leaf* (villagers, player, dropped items, insects, fish, and interactable objects) derives from `AcObjectBase`. To maintain a steady 30 FPS on the Nintendo 3DS hardware, `AcObjectBase` executes a two-tier visibility test each frame before issuing draw commands:

1. **Player-Relative Proximity Culling (Outdoor Town):**
   - For states with bit 1 set in `DAT_00887F00` (verified via `Core_CheckStateHasPlayerRelativeCulling` `0x005B3CEC`), the engine loops over all 4 possible players (`uVar8 < 4`).
   - For each active player (`Player_GetPlayerActorPointer` `0x005C2428`), it queries the player's 3D position vector `(X, Y, Z)` at offset `+0x14` via `Player_GetPlayerPosition` (`0x005C1D38`).
   - The actor's relative Z distance is bounded:  
     $$\text{DAT\_0094CE60} < (Z_{\text{actor}} - Z_{\text{player}}) < \text{DAT\_0094CE64}$$
   - The actor's relative X distance is bounded:  
     $$|X_{\text{actor}} - X_{\text{player}}| < \text{DAT\_0094CE68} + \text{radius}$$
   - If within bounds, visibility returns `1` immediately without needing full frustum evaluation.

2. **6-Plane Camera Frustum Intersection:**
   - If player-relative culling is inactive or disabled, the actor's world bounding sphere `puVar7` (position at `+0x54`, radius at `+0xA4`) is evaluated by `Camera_CheckFrustumIntersection` (`0x00743CFC`).
   - The bounding sphere is tested against 6 planes: Near, Far, Left, Right, Top, and Bottom.

3. **Drawing Dispatch:**
   - In `Actor_AcObjectBase_UpdateVisibility` (`0x001F3CE4`, vtable slot `+0x7C`), the result is cached into `*(actor + 0xA8)`.
   - In `Actor_AcObjectBase_Draw` (`0x001F4B0C`), if `*(actor + 0xA8) != 0`, the model drawing virtual method (`vtable + 0x18`) is invoked.

---

## 2. Decompiled Implementation [TOOL]

### `Actor_AcObjectBase_CheckFrustumVisibility` (`0x001F3D08`)

```c
undefined4 Actor_AcObjectBase_CheckFrustumVisibility(int actor)
{
  bool bVar1;
  int cameraMgr;
  int hasRelativeCulling;
  float *playerPos;
  uint activePlayerIdx;
  undefined4 isVisible;
  undefined4 *boundingSphere;
  uint playerSlot;
  float actorRadius;
  float playerX;
  float playerZ;
  
  cameraMgr = DAT_0094ddd8;
  actorRadius = *(float *)(actor + 0xa4);
  boundingSphere = (undefined4 *)(actor + 0xac);
  
  if (DAT_0094ddd8 == 0) {
    return 1;
  }
  
  Core_GetStateIndex();
  hasRelativeCulling = Core_CheckStateHasPlayerRelativeCulling();
  if (hasRelativeCulling == 0) {
    if (boundingSphere == (undefined4 *)0x0) {
      return 0;
    }
  }
  else {
    bVar1 = true;
    playerSlot = 0;
    do {
      playerPos = (float *)Player_GetPlayerPosition(playerSlot & 0xff, 1);
      if (playerPos != (float *)0x0) {
        activePlayerIdx = Player_GetActivePlayerIndex();
        if (activePlayerIdx == playerSlot) {
          int cameraFollow = *(int *)(cameraMgr + 0x1a4);
          playerX = *(float *)(cameraFollow + 0x24);
          playerZ = *(float *)(cameraFollow + 0x2c);
        }
        else {
          playerX = *playerPos;
          playerZ = playerPos[2];
        }
        bVar1 = false;
        playerZ = *(float *)(actor + 0x1c) - playerZ;
        if (((DAT_0094ce60 < playerZ) && (playerZ < DAT_0094ce64)) &&
           (ABS(*(float *)(actor + 0x14) - playerX) < DAT_0094ce68 + actorRadius)) {
          return 1;
        }
      }
      playerSlot = playerSlot + 1;
    } while ((int)playerSlot < 4);
    
    if (!bVar1 || boundingSphere == (undefined4 *)0x0) {
      return 0;
    }
  }
  
  // Set up bounding sphere coordinates from actor position (+0x54)
  *boundingSphere = *(undefined4 *)(actor + 0x54);
  *(undefined4 *)(actor + 0xb0) = *(undefined4 *)(actor + 0x58);
  *(undefined4 *)(actor + 0xb4) = *(undefined4 *)(actor + 0x5c);
  isVisible = Camera_CheckFrustumIntersection((float*)(cameraMgr + 0x1ac), (float*)boundingSphere);
  return isVisible;
}
```

### `Camera_CheckFrustumIntersection` (`0x00743CFC`)

```c
undefined4 Camera_CheckFrustumIntersection(float *frustumPlanes, float *sphere)
{
  float x = sphere[0];
  float y = sphere[1];
  float z = sphere[2];
  float radius = sphere[3];
  
  // Near / Far plane check
  float distZ = frustumPlanes[9] * y + frustumPlanes[10] * z + frustumPlanes[11] + frustumPlanes[8] * x;
  if ((frustumPlanes[28] < distZ - radius) || (distZ + radius < frustumPlanes[29])) {
    return 0;
  }
  
  // Left / Right plane check
  float distX = frustumPlanes[1] * y + frustumPlanes[2] * z + frustumPlanes[3] + frustumPlanes[0] * x;
  if (radius < distX * frustumPlanes[12] + distZ * frustumPlanes[14]) return 0;
  if (radius < distX * frustumPlanes[16] + distZ * frustumPlanes[18]) return 0;
  
  // Top / Bottom plane check
  float distY = frustumPlanes[5] * y + frustumPlanes[6] * z + frustumPlanes[7] + frustumPlanes[4] * x;
  if (radius < distY * frustumPlanes[21] + distZ * frustumPlanes[22]) return 0;
  if (radius < distY * frustumPlanes[25] + distZ * frustumPlanes[26]) return 0;
  
  return 1; // Inside viewing frustum
}
```
