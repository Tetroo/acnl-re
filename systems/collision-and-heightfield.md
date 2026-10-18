# Collision & Heightfield Engine Specification

## 1. Overview
The collision and heightfield engine in *Animal Crossing: New Leaf — Welcome amiibo* provides true 3D continuous terrain evaluation and tile movement clipping across the 42-acre town and all 96 indoor room configurations.

- **Primary Binary Files:**
  - `Bg/Data/grd_jmp.bin` (678,400 bytes): 265 outdoor acres $\times$ 2,560 bytes (`0xA00`).
  - `Bg/Data/idr_jmp.bin` (245,760 bytes): 96 indoor rooms $\times$ 2,560 bytes (`0xA00`).
- **Memory Footprint:** 361 total acre/room models ($265 + 96 = 361 = 0x169$).
- **Acre Model Table:** `.rodata` at VA `0x0094D4C4`.
- **Acre Category Byte Table:** `.rodata` at VA `0x0094DA68`.
- **Collision Attribute Table:** `DAT_0095c91e` (256 bytes).
- **Surface Material Table:** `DAT_0095b730` ($256 \times 8$ bytes).

---

## 2. Memory Structure: The 10-Byte Tile Node

Each $16 \times 16$ acre tile block is represented by 256 contiguous 10-byte nodes ($256 \times 10 = 2560 = 0xA00$ bytes).
Row stride is 160 bytes (`0xA0` = $16 \times 10$).

```cpp
#pragma pack(push, 1)
struct TileCollisionNode {
    uint16_t north; // Triangle 0: [4:0] center, [9:5] (+16,-16), [14:10] (-16,-16)
    uint16_t west;  // Triangle 1: [4:0] center, [9:5] (-16,-16), [14:10] (-16,+16)
    uint16_t south; // Triangle 2: [4:0] center, [9:5] (-16,+16), [14:10] (+16,+16)
    uint16_t east;  // Triangle 3: [4:0] center, [9:5] (+16,+16), [14:10] (+16,-16)
    uint8_t  collisionType; // Byte 8: Material / collision type ID
    uint8_t  flags;         // Byte 9: [1:0] Quadrant ID (0..3), [6] IsFlat, [7] IsRamp/Cliff
};
static_assert(sizeof(TileCollisionNode) == 10, "TileCollisionNode must be 10 bytes");
#pragma pack(pop)
```

### 2.1. Quad Sub-Triangle Geometry
Each tile is a $32.0 \times 32.0$ unit quad centered at $(0, 0)$. It is partitioned into 4 triangles converging at the center:

| Triangle | Word Offset | Packed Bitfields | 3D Vertices $(X, Y, Z)$ |
|---|---|---|---|
| **0 (North)** | `+0x00` (`north`) | `[4:0]` $Y_{\text{center}}$, `[9:5]` $Y_{\text{NE}}$, `[14:10]` $Y_{\text{NW}}$ | $P_0(0, y_c, 0)$, $P_1(+16, y_{\text{ne}}, -16)$, $P_2(-16, y_{\text{nw}}, -16)$ |
| **1 (West)**  | `+0x02` (`west`)  | `[4:0]` $Y_{\text{center}}$, `[9:5]` $Y_{\text{NW}}$, `[14:10]` $Y_{\text{SW}}$ | $P_0(0, y_c, 0)$, $P_1(-16, y_{\text{nw}}, -16)$, $P_2(-16, y_{\text{sw}}, +16)$ |
| **2 (South)** | `+0x04` (`south`) | `[4:0]` $Y_{\text{center}}$, `[9:5]` $Y_{\text{SW}}$, `[14:10]` $Y_{\text{SE}}$ | $P_0(0, y_c, 0)$, $P_1(-16, y_{\text{sw}}, +16)$, $P_2(+16, y_{\text{se}}, +16)$ |
| **3 (East)**  | `+0x06` (`east`)  | `[4:0]` $Y_{\text{center}}$, `[9:5]` $Y_{\text{SE}}$, `[14:10]` $Y_{\text{NE}}$ | $P_0(0, y_c, 0)$, $P_1(+16, y_{\text{se}}, +16)$, $P_2(+16, y_{\text{ne}}, -16)$ |

- **Height Scale Factor:** 5-bit packed height integers are converted to world elevation by shifting left by 3 bits ($\times 8$):
  $$Y_{\text{world}} = (Y_{\text{5bit}} \ll 3)$$
  - Beach level: $10 \ll 3 = 80.0f$
  - Lower Town level: $14 \ll 3 = 112.0f$
  - Upper Town level: $18 \ll 3 = 144.0f$
  - Railroad & Cliff Top: $22 \ll 3 = 176.0f$

---

## 3. Triangle Selection and Plane Equation

Inside `Town_GetTileTriangleVertices` (`0x006A8354`), the relative offset $(dx, dz)$ from tile center is tested against diagonal bisectors:

```
          dx + dz <= 0       |       dx + dz > 0
                             |
   dz - dx <= 0 : North (0)  |  dz - dx <= 0 : East (3)
   dz - dx >  0 : West (1)   |  dz - dx >  0 : South (2)
```

The plane height $Y$ is solved via `Town_CalculateTrianglePlaneHeight` (`0x006F5840`):
$$\vec{V}_1 = P_1 - P_0, \quad \vec{V}_2 = P_2 - P_1$$
$$\vec{N} = \vec{V}_1 \times \vec{V}_2 = (N_x, N_y, N_z)$$
$$Y(X, Z) = P_{0,y} - \frac{N_x (X - P_{0,x}) + N_z (Z - P_{0,z})}{N_y}$$

---

## 4. Traversability & Collision Attribute Table (`DAT_0095c91e`)

The byte at offset 8 (`collisionType`) is indexed into `DAT_0095c91e` (`Town_CheckCollisionAttributeBlocked` `0x005CD194`):
- `0`: Walkable solid terrain (Grass `0x14`, Beach sand `0x1F`, Stone tiles).
- `1`: Solid impassable barrier (Cliff faces, northern railway walls, large boulders).
- `2`: Water body (River streams `0x23`, Ocean surf `0xAA`).
- `3`: Water edge / waterfall boundary.

In addition, vertical step clipping prevents climbing sheer cliffs ($|\Delta Y| > 16.0f$) unless walking along designated ramp slopes (`flags & 0x80 != 0` or `!isFlat()`).
