#pragma once

#include <cstdint>

// [TOOL] Reverse-Engineered from ACNL:WA (EUR Multi5, Title ID 0004000000198F00)
// Functions: ResMesh_Initialize (0x004A8834), ResShape_InitializeVertexBuffers (0x004A7244),
//            ResShape_Initialize (0x004A65C4), ResModel_Initialize (0x004A4FFC),
//            ResModel_InitializeSubsystems (0x004A8E94)

namespace acnl::gfx {

#pragma pack(push, 1)

// [TOOL] 0x004A7244: 6 vertex stream buffers in ResShapeData
struct ResShapeVertexStreams {
    int32_t posBufferRelPtr;      // +0x00: Position stream (Magic 0x40000000)
    int32_t normBufferRelPtr;     // +0x04: Normal stream
    int32_t tangentBufferRelPtr;  // +0x08: Tangent stream
    int32_t colorBufferRelPtr;    // +0x0C: Color stream
    int32_t uv0BufferRelPtr;      // +0x10: Primary TexCoord0 stream (UV0)
    int32_t uv1BufferRelPtr;      // +0x14: Secondary TexCoord1 stream (UV1 - overlay / AO / mask)
};

// [TOOL] 0x004A65C4 & 0x004A4FFC: Shape header in CGFX CMDL
struct ResShapeData {
    ResShapeVertexStreams streams; // +0x00..+0x18: 6 vertex stream relative pointers
    uint32_t flags;                // +0x18: Shape flags
    uint8_t  padding_1c[0x10];     // +0x1C: Bounding box / sphere info
    uint32_t subMeshCount;         // +0x2C: Count of SubMeshes (drawing batches)
    int32_t  subMeshListRelPtr;    // +0x30: Rel pointer to SubMesh pointer array
    uint32_t vertexBufferCount;    // +0x38: Interleaved / separate buffer count
    int32_t  vertexBufferListRelPtr;// +0x3C: Rel pointer to VertexBuffer pointer array
};

// [TOOL] 0x004A8834: Mesh header in CGFX CMDL (Binds Shape to Material)
struct ResMeshData {
    uint32_t magic;                // +0x00: 0x10000001 (SOBJ)
    uint32_t revision;             // +0x04: Revision
    uint8_t  padding_08[0x10];     // +0x08..+0x18: Name & internal links
    uint32_t shapeIndex;           // +0x18: Index of Shape in CMDL shapes list (+0xC8)
    uint32_t materialIndex;        // +0x1C: Index of Material in CMDL materials dict (+0xC0)
    uint8_t  padding_20[0x08];     // +0x20..+0x28
    uint32_t skinningNodeIndex;    // +0x28: Bone / skinning node index (passed to 0x0048D20C)
    uint32_t flags;                // +0x2C: Mesh flags
    uint8_t  padding_30[0x38];     // +0x30..+0x68
    uint32_t displayListPtr;       // +0x68: GPU display list command buffer pointer
    uint32_t displayListSize;      // +0x6C: Display list byte size (copied to DAT_00973a7c)
};

// [TOOL] 0x004A4FFC & 0x004A8E94: Model master header in CGFX CMDL
struct ResModelData {
    uint32_t magic;                // +0x00: 'CMDL' (0x4C444D43)
    uint32_t revision;             // +0x04
    uint8_t  padding_08[0x10];     // +0x08
    uint32_t initFlags;            // +0x18: 0x80 = Material, 0x100 = Skeleton, 0x200 = Shape
    uint8_t  padding_1c[0x98];     // +0x1C..+0xB4: Matrices, bone hierarchy, bounding box
    uint32_t meshCount;            // +0xB4: Count of ResMesh nodes
    int32_t  meshListRelPtr;       // +0xB8: Rel pointer to ResMesh pointer array
    uint32_t materialCount;        // +0xBC: Count of Materials
    int32_t  materialsRelPtr;      // +0xC0: Rel pointer to Materials dictionary
    uint32_t shapeCount;           // +0xC4: Count of Shapes
    int32_t  shapesRelPtr;         // +0xC8: Rel pointer to Shapes list
    uint8_t  padding_cc[0x1BC];    // +0xCC..+0x288
    int32_t  activeMaterialIdx;    // +0x28C: Active material index
    uint32_t resourceCount;        // +0x290: Count of model resources
    int32_t  resourceListRelPtr;   // +0x294: Rel pointer to resource pointer array
};

#pragma pack(pop)

} // namespace acnl::gfx
