# Items & Field Drops Subsystem

> [!NOTE] Fully Reverse-Engineered & Verified
> Address binding: EUR Multi5 (`0004000000198F00`), `exefs.elf` SHA-256 `43b71edf...`.
> All structures, offsets, and formulas below are extracted from Ghidra decompilation and binary memory dumps.

---

## 1. Ground Drop & Field Item Architecture

When an item is dropped onto the town ground (from player pockets, struck from trees/rocks, or naturally spawned on the beach), it enters the **Field Object Subsystem** managed by `BsFgProc`.

### 1.1 Core Reverse-Engineered Functions

| Function Name | Virtual Address | Role |
|---|---|---|
| [`Item_ResolveDropModelName`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) | `0x00535138` | Resolves 3D model string from `FgItemOutside.bcres` / `FgItemInside.bcres` via table `0x00877024`. |
| [`Item_GetParamRecord`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) | `0x00535200` | Looks up 30-byte item parameter record from `Item/Param/Item.bin` buffer (`DAT_00a17390 + itemIndex * 0x1E`). |
| [`Town_TileCoordToWorldPos`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) | `0x006a5e04` | Translates integer tile grid coordinates `(tileX, tileY)` into continuous 3D world space. |
| [`Item_SetupDropActorTransform`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) | `0x0058eaf8` | Configures 3D actor transform, tile center snapping, 1.0f scale, and shadow flags at `+0x74`. |
| [`Item_SpawnGroundDropOnTile`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) | `0x0058f778` | Spawns drop actor on tile: handles special items (dig cracks, holes, wrapped gifts), resolves model. |
| [`Item_RenderDropActor`](file:///c:/Users/user/Documents/acnl_re/types/symbols.h) | `0x0058f2f0` | Renders ground item actor: constructs 4x3 matrix via `Math_Matrix4x3`, dispatches CGFX submesh draw calls, and projects shadow blob. |

---

## 2. World Coordinate Positioning Formula

In `Town_TileCoordToWorldPos` (`0x006a5e04`), the game translates integer tile indices into continuous world coordinates:

$$X_{\text{world}} = \text{tileX} \times 32.0 + 16.0$$
$$Z_{\text{world}} = \text{tileY} \times 32.0 + 16.0$$
$$Y_{\text{world}} = \text{CollisionWorld::getGroundElevation}(\text{tileX}, \text{tileY})$$

- **Tile Grid:** Each acre consists of $16 \times 16$ tiles of size $32.0 \times 32.0$ units.
- **Centering:** Items are centered with $+16.0\text{f}$ offset along both $X$ and $Z$ axes inside the tile.
- **Scale:** Standard items are rendered with authentic scale **$1.0\text{f}$** (`0x3f800000`). Small beach seashells or flora use subtle variation scales ($0.86\text{f} - 1.01\text{f}$).

---

## 3. Drop Model Selection Table (`0x00877024`)

In `Item_ResolveDropModelName` (`0x00535138`), the 16-bit Item ID is looked up in `Item/Param/Item.bin` (30 bytes per entry). Byte `+0x0B` is the **Drop Model Type** (`0..169` / `0x00..0xA9`), which indexes the 12-byte table at `0x00877024`:

```cpp
struct DropModelEntry {
    const char* outsideModelName; // Pointer to ASCII model in FgItemOutside.bcres
    const char* insideModelName;  // Pointer to ASCII model in FgItemInside.bcres
    uint32_t flags;               // Display & collision flags (0x0001 = standard drop, 0x0002 = special actor)
};
```

### Key Drop Model Type Mappings:

| Type ID | Outside Model (`FgItemOutside.bcres`) | Inside Model (`FgItemInside.bcres`) | Flags | Description |
|---|---|---|---|---|
| `0x00` | `fg_apple_out` | `fg_apple` | `0x0001` | Fresh Apple |
| `0x05` | `fg_cherry_out` | `fg_cherry` | `0x0001` | Fresh Cherry |
| `0x07` | `fg_leaf_out` | `fg_leaf` | `0x0001` | Furniture Drop (Iconic Green Leaf) |
| `0x08` | `fg_leaf_R_out` | `fg_leaf_R` | `0x0001` | Refurbished / Special Furniture Leaf |
| `0x0A` | `fg_paperbag_out` | `fg_seed` | `0x0001` | Flower Seed Bag |
| `0x0E` | `fg_toolbox_D_out` | `fg_scoop` | `0x0001` | Standard Shovel |
| `0x2A` | `fg_fossil_out` | `fg_fossil` | `0x0001` | Unidentified Fossil |
| `0x2C` | `fg_moneybag_out` | `fg_moneybag` | `0x0001` | Bells Money Bag |
| `0x2D` | `fg_coin_out` | `fg_coin` | `0x0001` | Loose Bell Coin |
| `0x4B` | `int_shl_sanddollar` | `int_shl_sanddollar` | `0x0001` | Sand Dollar Seashell |
| `0x80` | `fg_apple_pile_out` | `fg_apple_pile` | `0x0001` | Basket of Apples (up to 9 fruits) |
| `0x84` | `fg_cherry_pile_out` | `fg_cherry_pile` | `0x0001` | Basket of Cherries |
| `0xA3` | `fg_4leaf_clover_out`| `fg_leaf` | `0x0002` | Four-Leaf Clover |
| `0xA9` | `fg_lamp_out` | `fg_leaf` | `0x0002` | Magic Lamp (Wisp / amiibo) |
| `Fallback` | `fg_apple_out` | `fg_apple` | - | Any ID $\ge 170$ defaults to `fg_apple_out`. |

---

## 4. Ground Drop Shadow Projection (`shadow blob`)

In `Item_SetupDropActorTransform` (`0x0058eaf8`) and `FUN_0058ed08`:
- Word `+0x74` stores shadow properties:
  - Byte 1 (`+0x01`): Shadow size and type.
  - Bit 28 (`0x10000000`): Shadow enabled bit.
- The ground drop shadow is a quad centered on the item's ground position:
  - Width: $\approx 16.0\text{f}$ world units (half-tile diameter).
  - Shape: Soft radial gradient (circular dark blob).
  - Alpha modulation: Multiplicative or alpha blend (`GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA`) slightly above ground ($Y + 0.1\text{f}$) to prevent Z-fighting.
