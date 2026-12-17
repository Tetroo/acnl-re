# Flora & Flower Subsystem (ACNL: Welcome amiibo)

> [!IMPORTANT]
> **Byte-Exact & Reverse-Engineered:** All addresses, item IDs, table offsets, and geometry coordinates documented below are derived directly from `tools/ctr-elf/output/exefs.elf` (EUR Multi5 Title `0004000000198F00`) and RomFS assets.

---

## 🌸 1. Overview & Separation: Planted Flora vs Loose Drops

In Animal Crossing: New Leaf, flowers on town tiles are **planted landscape entities**, distinct from loose dropped pocket items:
1. **Loose Dropped Items (`fg_*`):**
   - Dropped from player inventory via "Drop".
   - Stored with drop model index from table `0x00877024`.
   - Render with authentic projection shadow blob (`Item_RenderDropActor` `0x0058f2f0`), origin at base ($Y \approx 0$).
   - In `Item.bin`, flower items have drop index `7` (`fg_leaf_out`), meaning dropping a flower in a room or invalid spot results in a leaf.
2. **Planted Flora (`flw_*`):**
   - Created when player selects "Plant" (Посадить).
   - Placed directly onto the $16 \times 16$ tile grid of the acre.
   - 3D model loaded from `RomFS/Item/Model/%s.bcres` via `Item_LoadModelByItemId` (`0x005360b0`) using index table `DAT_00870950`.
   - Has centered origin $Y \in [-7.09, +7.09]$ with stem submerged if not raised by $+7.09\text{f}$ baseline.

---

## 📋 2. Item IDs & Model Table (45 Flower Species)

All 45 flower varieties occupy consecutive Item IDs from `0x292F` to `0x295B` (Indices 2351 to 2395 in `DAT_00870950`):

| Item ID | Index | Model Name | Description |
|---|---|---|---|
| `0x292F` | 2351 | `flw_tulip_rd` | Red Tulip |
| `0x2930` | 2352 | `flw_tulip_wt` | White Tulip |
| `0x2931` | 2353 | `flw_tulip_ye` | Yellow Tulip |
| `0x2932` | 2354 | `flw_tulip_pi` | Pink Tulip (Hybrid) |
| `0x2933` | 2355 | `flw_tulip_vi` | Purple Tulip (Hybrid) |
| `0x2934` | 2356 | `flw_tulip_bk` | Black Tulip (Hybrid) |
| `0x2935` | 2357 | `flw_tulip_or` | Orange Tulip (Hybrid) |
| `0x2936` | 2358 | `flw_pansy_wt` | White Pansies |
| `0x2937` | 2359 | `flw_pansy_ye` | Yellow Pansies |
| `0x2938` | 2360 | `flw_pansy_rd` | Red Pansies |
| `0x2939` | 2361 | `flw_pansy_vi` | Purple Pansies (Hybrid) |
| `0x293A` | 2362 | `flw_pansy_ry` | Red-Yellow Pansies (Hybrid) |
| `0x293B` | 2363 | `flw_pansy_bl` | Blue Pansies (Hybrid) |
| `0x293C` | 2364 | `flw_cosmos_wt` | White Cosmos |
| `0x293D` | 2365 | `flw_cosmos_rd` | Red Cosmos |
| `0x293E` | 2366 | `flw_cosmos_ye` | Yellow Cosmos |
| `0x293F` | 2367 | `flw_cosmos_pi` | Pink Cosmos (Hybrid) |
| `0x2940` | 2368 | `flw_cosmos_or` | Orange Cosmos (Hybrid) |
| `0x2941` | 2369 | `flw_cosmos_bk` | Black Cosmos (Hybrid) |
| `0x2942` | 2370 | `flw_rose_rd` | Red Rose |
| `0x2943` | 2371 | `flw_rose_wt` | White Rose |
| `0x2944` | 2372 | `flw_rose_ye` | Yellow Rose |
| `0x2945` | 2373 | `flw_rose_pi` | Pink Rose (Hybrid) |
| `0x2946` | 2374 | `flw_rose_or` | Orange Rose (Hybrid) |
| `0x2947` | 2375 | `flw_rose_vi` | Purple Rose (Hybrid) |
| `0x2948` | 2376 | `flw_rose_bk` | Black Rose (Hybrid) |
| `0x2949` | 2377 | `flw_rose_bl` | Blue Rose (Rare Hybrid) |
| `0x294A` | 2378 | `flw_rose_gl` | Gold Rose (Wilted Black + Gold Can) |
| `0x294B` | 2379 | `flw_carna_rd` | Red Carnation |
| `0x294C` | 2380 | `flw_carna_pi` | Pink Carnation |
| `0x294D` | 2381 | `flw_carna_wt` | White Carnation |
| `0x294E` | 2382 | `flw_yuri_wt` | White Lily |
| `0x294F` | 2383 | `flw_yuri_ye` | Yellow Lily |
| `0x2950` | 2384 | `flw_yuri_re` | Red Lily |
| `0x2951` | 2385 | `flw_yuri_or` | Orange Lily (Hybrid) |
| `0x2952` | 2386 | `flw_yuri_pi` | Pink Lily (Hybrid) |
| `0x2953` | 2387 | `flw_yuri_bk` | Black Lily (Hybrid) |
| `0x2954` | 2388 | `flw_violet_vi` | Purple Violet |
| `0x2955` | 2389 | `flw_violet_bl` | Blue Violet |
| `0x2956` | 2390 | `flw_violet_wt` | White Violet |
| `0x2957` | 2391 | `flw_violet_ye` | Yellow Violet |
| `0x2958` | 2392 | `flw_lily` | Jacob's Ladder / Lily of the Valley |
| `0x2959` | 2393 | `flw_4leaf_clover` | Four-leaf Clover |
| `0x295A` | 2394 | `flw_dandelion0` | Yellow Dandelion |
| `0x295B` | 2395 | `flw_dandelion1` | White Dandelion Puff |

---

## ⚙️ 3. Tile Attributes & Growth Logic

- **Category Byte (`Item.bin` record offset `+0x0A`):**
  - Read via `Item_GetCategoryFromRecord` (`0x002fcbc4`).
  - Flowers report category `0x40` (and `0x3C` in internal checks).
- **Watered Flag:**
  - Extracted via `Town_FloraTile_GetWateredFlag` (`0x002fcc00`): `*(ushort*)(tileData + 2) >> 0xF`.
  - Bit 15 set = flower was watered today (shimmers, will not wilt tomorrow).
  - Bit 15 clear = unwatered.
- **Daily Tick (`Town_ProcessFloraTileGrid` `0x002ffd1c`):**
  - Weather check: Rain/snow automatically waters all flowers (`Town_BsGrowUp_UpdateDailyFloraGrowth` `0x001175bc`).
  - If unwatered and dry, flower enters wilted state (`_dry.bcres`).
  - Adjacent flowers of compatible colors trigger hybrid breeding algorithm.

---

## 🎨 4. Model Anatomy & Geometry Coordinates

Inspecting `flw_pansy_ye.bcres` and `flw_rose_rd.bcres`:
- **Submeshes:**
  1. `df_m` (Stem): Texture `int_stm_flw_pansy.acnltex` (or `int_stm_flw_rose.acnltex`).
  2. `m_flower` (Petals): Texture `int_flw_pansy_ye.acnltex` (or `int_flw_rose_rd.acnltex`).
- **Bounding Box Comparison:**
  - Dropped item (`fg_apple_out`): $Y \in [-0.84, 15.04]$ (origin at base, sits on ground).
  - Ground flower (`flw_pansy_ye`): $X \in [-13.60, 13.60]$, $Y \in [-7.09, 7.09]$, $Z \in [-9.08, 9.08]$.
  - **Critical Elevation Finding:** The flower's local origin $(0, 0, 0)$ is at its geometric center! Placing it at $Y = 0.0\text{f}$ submerges the bottom $7.09$ units (the entire stem and lower leaf layer) into the ground terrain. It must be elevated by $+7.09\text{f}$ to rest cleanly on top of the soil.
- **Polygon Winding:**
  - Models feature explicit double-sided geometry with reversed vertex index order (e.g. Tri 206 `420, 421, 419` and Tri 208 `420, 419, 421`).
  - However, for consistent visual fidelity without edge clipping in our PC pipeline, `glDisable(GL_CULL_FACE)` is required when drawing flowers and foliage.
