# Systems: Animation, Skeletal Rigging & Wind Dynamics (Stage 6)

## 1. Overview & Architecture
The animation pipeline in *Animal Crossing: New Leaf — Welcome amiibo* operates across three distinct tiers:
1. **Tier 1: Material & UV Coordinate Animation (`CANM`)** — Drives fluid water simulation (rivers, waterfalls, ocean waves, smoke spray).
2. **Tier 2: Skeletal Rigging & Interpolation (`SKLA`)** — Drives 18-bone humanoid characters, villager animals, and tool gestures across 14 discrete banks and 630 animations.
3. **Tier 3: Wind Dynamics & Foliage Sway** — Dynamic wind simulation driving tree shaking, foliage flutter, and 5-slot gust harmonics.

---

## 2. Tier 1: UV Texture Coordinate Animation (`m_river`, `m_fall`, `m_ocean`)
- **Container:** `Bg/Outdoor/Animation/common.bcres` (4,593 bytes) containing animation sequence `grd_M_F`.
- **Target Materials:**
  - `m_river`: Main river surface translation.
  - `m_fall`: Waterfall rapid descent translation.
  - `m_ocean`: Ocean water surface waves.
  - `m_wave`: Shoreline wave translation and scale oscillation.
  - `m_bottom`: Riverbed refractive texture shift.
  - `m_kemuri`: Waterfall spray / mist foam animation.
- **Playback Rate:** Configured to `2.0f` (`0x40000000`) in [`Town_AcreModel_InitMaterialsAndUvAnimation`](../functions/006CF1F0_Town_AcreModel_InitMaterialsAndUvAnimation.md) (`0x006CF1F0`).
- **Cyclic Frame Wrap Formula:** Evaluated in [`Gfx_Anim_WrapFrameLoop`](../functions/004D3B60_Gfx_Anim_WrapFrameLoop.md) (`0x004D3B60`):
  $$\text{frame} = \text{start} + \text{fmodf}((\text{current} - \text{start}) + (\text{end} - \text{start}), \text{end} - \text{start})$$
  *(utilizing `floorf` for negative underflows and `fmodf` for floating-point cycle remainder)*.

---

## 3. Tier 2: Skeletal Rigging & 18-Bone Humanoid Rig
- **Base Skeleton Model:** `Player/sklt_mdl/Common.bcres` (`sklt_cmn_mdl`).
- **18-Bone Hierarchy:**
  1. `root` (`+0x00`): World root alignment
  2. `base` (`+0x01`): Pelvis anchor
  3. `chest` (`+0x02`): Torso & upper body tilt
  4. `Larm1` (`+0x03`): Left shoulder
  5. `Larm2` (`+0x04`): Left elbow
  6. `Lhand` (`+0x05`): Left wrist / tool grip
  7. `Rarm1` (`+0x06`): Right shoulder
  8. `Rarm2` (`+0x07`): Right elbow
  9. `Rhand` (`+0x08`): Right wrist / tool grip
  10. `head` (`+0x09`): Head rotation & look-at
  11. `feel` (`+0x0A`): Facial expression blend / nose / hat anchor
  12. `waist` (`+0x0B`): Lower waist
  13. `Lfoot1` (`+0x0C`): Left hip
  14. `Lfoot2` (`+0x0D`): Left knee
  15. `Lfoot3` (`+0x0E`): Left ankle / foot
  16. `Rfoot1` (`+0x0F`): Right hip
  17. `Rfoot2` (`+0x10`): Right knee
  18. `Rfoot3` (`+0x11`): Right ankle / foot
- **Socket Attachment Nodes:**
  - `eye`: Eye decal animation
  - `mouth`: Animalese speech sync
  - `hitem`: Held tool / item slot
  - `chair`: Seated interaction pivot
  - `foots` / `footp`: Footstep audio triggers and particle emitters
  - `move`: Motion vector displacement

### Animation Registry & Management:
- **`AnimParam.bin` (11,360 bytes):**
  - Manages **630 discrete animations** (`0x276`).
  - Stride per animation: **18 bytes** (`0x12`).
  - Read via [`HumanAnim_GetParamRecordByIndex`](../functions/006E4748_HumanAnim_GetParamRecordByIndex.md) (`0x006E4748`).
- **14 Animation Banks:**
  - AutoCamp, AutoCampOrIndoor, Barber, Cafe, Common, DJKK, DownTown, Fortune, Indoor, MinigameCommon, MinigameEscape, MinigamePuzzle, ResetCenter, ToolStage.
  - Loaded via [`HumanAnim_LoadBankBcres`](../functions/006E4558_HumanAnim_LoadBankBcres.md) (`0x006E4558`) with `0x80` alignment.
  - Bound via [`HumanAnim_BindBankAnimations`](../functions/006E4228_HumanAnim_BindBankAnimations.md) (`0x006E4228`).
  - Fallback idle: `"nml_wait1"`.

---

## 4. Tier 3: Foliage Sway, Tree Shaking & Wind Gusts
- **Tree Shaking Mechanic ([`0x0059BC3C`](../functions/0059BC3C_Flora_Tree_TriggerShakeAnimation.md)):**
  - Triggered by player interaction from Left or Right.
  - Impulse: $\pm 24.0\text{f}$ lateral force (`0xC1C00000` / `0x41C00000`), height offset $+45.0\text{f}$ (`0x42340000`).
  - Plays `shakeL_wait` / `shakeR_wait` animations from `"Fg/Bcres/FgObjAnim.bcres"`.
- **Wind Gust Simulation ([`0x001E7E98`](../functions/001E7E98_Weather_UpdateWindGustsAndHarmonics.md)):**
  - Tracks 5 concurrent wind gust slots.
  - Each gust is evaluated using a piecewise triangle envelope:
    - Attack keyframe (`DAT_009aa64c`)
    - Peak force keyframe (`DAT_009aa660`)
    - Decay keyframe (`DAT_009aa674`)
  - Interpolates dual-harmonic sway resonance vectors:
    - Primary wind force (`DAT_009b1978`)
    - Secondary harmonic (`DAT_009b1988`)
    - Foliage resonance (`DAT_009b19b8`)
    - Tree canopy deflection (`DAT_009b1998`)
