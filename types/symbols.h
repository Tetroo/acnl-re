// Auto-generated symbols.h for ACNL Reimplementation (PC Port)
#pragma once
#include <cstdint>

namespace acnl::symbols {

    // Clears .bss section (0x00981740..0x00AF7494) during CRT startup.
    inline constexpr uintptr_t Core_Crt_ZeroBss = 0x00100024;

    // Allocates WeatherHeap block (0x7600=30208 bytes) via heap API; stores ptr in DAT_00951c44. Heap API FUN_002f6e48/5c/70 not yet documented.
    inline constexpr uintptr_t Weather_InitWeatherHeap = 0x001003bc;

    // Per-frame update tick for a state manager object. Flushes pending state transitions across multiple subsystems, then che
    inline constexpr uintptr_t Time_StateManagerUpdateTick = 0x00100684;

    // Cleans up and destructs weather heap objects
    inline constexpr uintptr_t Weather_CleanupWeatherHeap = 0x001009e4;

    // Beach seashell & flora spawner: picks 1 of 10 seashell species (0x208C..0x2095) via cumulative tables based on player item luck (Table 0 Bad, Table 1 Normal, Table 2 Good).
    inline constexpr uintptr_t Town_ProcessFloraTileGrid_SpawnFloraCallback = 0x0010446c;

    // Applies overnight pending room size expansion (0->2 for 6x6, 2->3 for 8x8), clears pending flag, and triggers furniture migration
    inline constexpr uintptr_t Town_HouseUpgradeRoomSize = 0x0010b9b0;

    // Initializes the 142,284-byte villager save region (10 resident slots + newcomer moving queue)
    inline constexpr uintptr_t Save_InitVillagersBlock = 0x0011253C;

    // First sub-ctor called in FUN005ca4f4's chain, at param1 = iVar1 + 0x29200 (where iVar1 is the cursor after the initial D
    inline constexpr uintptr_t Town_GridSubObjectConstructor = 0x00112584;

    // AUDIT 2026-09-07: does NOT iterate all 20 acres -- picks ONE random eligible acre via bounded RNG and processes it via Town_ProcessFloraTileGrid, then returns early. See systems/flora-growth.md.
    inline constexpr uintptr_t Town_AdvanceFloraGrowthForPlayableAcres = 0x00114e10;

    // Main daily flora tick: checks rain/snow weather to auto-water all flowers and triggers acre flora update.
    inline constexpr uintptr_t Town_BsGrowUp_UpdateDailyFloraGrowth = 0x001175bc;

    // Monitors GameDateTime day-of-month and executes acre scan when date advances.
    inline constexpr uintptr_t Town_BsGrowUp_CheckDayChange = 0x001176c4;

    // Main CTR nnMain entry: initializes 0x31b8000-byte heap, Core_Main_EntryPoint, FrameworkCtr, static CROs, display buffers, and enters run.
    inline constexpr uintptr_t Core_NnMain = 0x0011c7b4;

    // Initializes sead::DefaultGfxMemoryMgrCtr and top/bottom display framebuffers (0x400/0x401).
    inline constexpr uintptr_t Core_GameFramework_SetupDisplayBuffers = 0x0011ccc4;

    // Loads static.crs and .crr/static.crr CRO metadata modules.
    inline constexpr uintptr_t Core_Cro_LoadStaticModules = 0x0011d470;

    // Application entry point. Initializes core services, waits for applet readiness, then enters the main game loop via FUN00
    inline constexpr uintptr_t Core_Main_EntryPoint = 0x0011d538;

    // Initializes core 3DS OS services required before the game loop starts. Contains IPC calls via SVC 0x24 (WaitSynchronizat
    inline constexpr uintptr_t Core_AppServiceInitializer = 0x0011e3d8;

    // The main game loop / application lifecycle function. Manages three initialization phases (tracked via bytes in appstate)
    inline constexpr uintptr_t Core_MainGameLoop = 0x0011edfc;

    // Converts a date object to a 64-bit tick representation. Called as Phase 1 of FUN00308F5C before tick-space arithmetic.
    inline constexpr uintptr_t Time_ConvertDateToTicks = 0x00124120;

    // Computes current wall-clock time by combining: 1. Elapsed ticks since startup (from FUN0012994C) 2. Base wall-clock time
    inline constexpr uintptr_t Time_ConvertTicksToWallClock = 0x00124154;

    // Converts a 64-bit tick value back to a date struct. Inverse of FUN00124120. Core utility for the entire date arithmetic
    inline constexpr uintptr_t Time_ConvertTicksToDate = 0x00126514;

    // Converts a broken-down date/time into a single 64-bit integer timestamp. Used as the foundation of all date arithmetic i
    inline constexpr uintptr_t Time_CalculateJulianDay = 0x001296bc;

    // Returns the current time as a 64-bit tick count derived from the 3DS system tick counter. Critically: this is not a dire
    inline constexpr uintptr_t Time_ReadCalibratedSystemTicks = 0x0012994c;

    // Waits for a service handle to become ready (SVC 0x24 = WaitSynchronization1), then proceeds to open the service port via
    inline constexpr uintptr_t Core_ServiceHandleWaitIpcInit = 0x0012a53c;

    // Destructor / cleanup function for the gardenplus.dat save buffer. Checks if the buffer is loaded, calls C++ destructors
    inline constexpr uintptr_t Save_CleanupSaveDataBuffer = 0x0012cc9c;

    // Converts a calendar date to a Julian Day Number (or equivalent day-count integer), using an epoch anchored at year 2000.
    inline constexpr uintptr_t Time_JulianDayNumberCalculator = 0x0012f8a0;

    // Computes a tick/Julian Day value from (year, month, dayfield). Variant of FUN0012F8A0 used specifically for sub-field no
    inline constexpr uintptr_t Time_JulianDaySubFieldCalculator = 0x0012f998;

    // Copies 4x3 affine transform matrix (12 32-bit floats, 48 bytes) from source to destination buffer.
    inline constexpr uintptr_t Math_Matrix4x3_Copy = 0x00134540;

    // Reorders and packs 4x3 matrix elements into GPU uniform registers with command header 0xBF02C1.
    inline constexpr uintptr_t Gfx_Matrix4x3_PackGpuUniform = 0x00148918;

    // Multiplies two 4x3 affine transformation matrices
    inline constexpr uintptr_t Math_Matrix4x3_Multiply = 0x0014ef44;

    // Transforms a 3D point by 4x3 affine transformation matrix: out = M * [x, y, z, 1]^T
    inline constexpr uintptr_t Math_Matrix4x3_TransformPoint = 0x0014f3f0;

    // Transforms a 3D vector by 3x3 matrix: out = M3x3 * v
    inline constexpr uintptr_t Math_Matrix3x3_TransformVector = 0x0014f42c;

    // Transforms a 3D vector by 4x3 matrix linear basis: out = M4x3_linear * v (ignores translation)
    inline constexpr uintptr_t Math_Matrix4x3_TransformVector = 0x0014f460;

    // Component-wise 3D vector division: out = (a.x/b.x, a.y/b.y, a.z/b.z)
    inline constexpr uintptr_t Math_Vector3_Divide = 0x0014f49c;

    // Scales 3D vector by scalar factor: out = s * v
    inline constexpr uintptr_t Math_Vector3_Scale = 0x0014f4b8;

    // Divides 3D vector by scalar factor using reciprocal multiplication: out = v * (1.0 / s)
    inline constexpr uintptr_t Math_Vector3_DivideScalar = 0x0014f4d0;

    // Computes 3D vector multiply-accumulate: out = b + a * t (ray point origin + dir * t)
    inline constexpr uintptr_t Math_Vector3_MultiplyAdd = 0x0014f4f4;

    // Normalizes 3D vector in-place: v = v / sqrt(x^2 + y^2 + z^2)
    inline constexpr uintptr_t Math_Vector3_Normalize = 0x0014f510;

    // Calculates cross product of two 3D vectors: out = a x b
    inline constexpr uintptr_t Math_Vector3_CrossProduct = 0x0014f558;

    // Evaluates sin and cos simultaneously from 256-entry LUT with 24-bit fixed point interpolation
    inline constexpr uintptr_t Math_SinCos_EvaluateInterpolatedLUT = 0x0014f580;

    // Looks up entry point name in FEN1 hash table and returns root node index for flowchart execution
    inline constexpr uintptr_t Msbf_FindEntryPointNode = 0x00159634;

    // Returns bounds-checked pointer to raw data within an MSB section given relative byte offset
    inline constexpr uintptr_t Msg_GetSectionDataPtr = 0x00159718;

    // Performs reverse lookup in LBL1 table finding label key string corresponding to given string index
    inline constexpr uintptr_t Msbt_GetLabelNameByIndex = 0x00159750;

    // Resolves 16-byte FLW3 flowchart node descriptor at given node index in MSBF
    inline constexpr uintptr_t Script_MsbfGetNode = 0x001597d4;

    // Retrieves pointer to UTF-16LE text string from TXT2 section by 0-based string index
    inline constexpr uintptr_t Msbt_GetStringByIndex = 0x00159804;

    // Convenience lookup combining label hash search and TXT2 pointer extraction returning UTF-16 string
    inline constexpr uintptr_t Msbt_GetStringByLabel = 0x00159848;

    // Searches LBL1 label hash bucket for matching key string and returns 32-bit string index or 0xFFFFFFFF
    inline constexpr uintptr_t Msbt_FindStringIndexByLabel = 0x001598AC;

    // Initializes MSBF (Message Studio Binary Flow) parser validating MsgFlwBn magic BOM and mapping FLW3 FEN1 REF1 sections
    inline constexpr uintptr_t Msg_MsbfFile_Init = 0x001599A8;

    // Initializes MSBF event flowchart descriptor: validates MsgFlwBn magic and resolves sections FLW3, FEN1, REF1
    inline constexpr uintptr_t Script_MsbfFile_Init = 0x001599bc;

    // Initializes MSBT (Message Studio Binary Text) parser validating MsgStdBn magic BOM and mapping LBL1 TXT2 ATR1 ATO1 TSY1 sections
    inline constexpr uintptr_t Msg_MsbtFile_Init = 0x00159A30;

    // Initializes MSBP (Message Studio Binary Project) parser validating MsgPrjBn magic and resolving CLR1 CLB1 CTI1 sections
    inline constexpr uintptr_t Msg_MsbpFile_Init = 0x00159AF0;

    // Parses 32-byte MSB header validates BOM 0xFEFF and loads 16-byte aligned section descriptors
    inline constexpr uintptr_t Msg_Header_ParseSections = 0x00159C74;

    // Computes multiplicative hash (accumulator * 1170 + char) modulo bucket count for LBL1 label lookup
    inline constexpr uintptr_t Msbt_CalculateLabelHash = 0x00159DE4;

    // Exact-length string equality comparison for MSBT label lookup matching
    inline constexpr uintptr_t Msbt_CompareStringExact = 0x00159E34;

    // Searches section table by 4-byte FourCC tag (LBL1 TXT2 FLW3 FEN1) returning section index or 0xFFFFFFFF
    inline constexpr uintptr_t Msg_FindSectionByTag = 0x00159F08;

    // Moves a furniture item from (src_x, src_y) to (dst_x, dst_y), handling 1x2 multi-tile secondary slots and bitmap bit migration
    inline constexpr uintptr_t Town_HouseMoveFurnitureItem = 0x0016daf8;

    // Returns runtime acre data pointer (col < 7, row < 7) using strides 0x108 (264B) per col and 0x738 (1848B) per row.
    inline constexpr uintptr_t Town_BgModelMgr_GetAcreStructPointer = 0x0018e6e4;

    // Initializes BgModel entry for BgModelMgr subsystem via FUN_003175c8 using string "BgModelMgr".
    inline constexpr uintptr_t Town_BgModelMgr_InitBgModel = 0x0018e70c;

    // Loads 3D acre model from RomFS: Bg/Outdoor/Models/%s.bcres (outdoor) or Bg/Indoor/Models/%s.bcres (indoor). Stride: mgr + 8 + row * 0x738 + col * 0x108.
    inline constexpr uintptr_t Town_BgModelMgr_LoadAcreModelBcres = 0x0018e768;

    // Constructs equipped hand tool actor and binds vtable 0x008e9b84
    inline constexpr uintptr_t Item_BsHandItem_ctor = 0x0018fc08;

    // Dispatches 2D lyt layout rendering for 16 pocket item slots and active item cursor.
    inline constexpr uintptr_t UI_BsMenuItem_DrawPocketsUI = 0x0019f2f4;

    // Initializes 16 pocket item icon sprites, equips hand slot layout, and binds touch callbacks.
    inline constexpr uintptr_t UI_BsMenuItem_InitPocketsMenu = 0x0019f37c;

    // AUDIT 2026-09-07: real code is a generic focus/dirty-flag dispatcher (toggles state bits, calls a vtable callback + two redraw calls at +0xE0/+0xD44). No drag-and-drop, fruit stacking, or context-menu logic found. See systems/inventory.md.
    inline constexpr uintptr_t UI_BsMenuItem_UpdatePocketsTouchAndButtons = 0x0019f768;

    // Closes pockets menu, saves inventory ordering to active player buffer, and resumes gameplay.
    inline constexpr uintptr_t UI_BsMenuItem_ClosePocketsMenu = 0x0019fa5c;

    // Constructs pockets 16-slot inventory UI actor
    inline constexpr uintptr_t UI_BsMenuItem_ctor = 0x0019fd24;

    // Destructor for CameraGame class (RTTI 0x008C8EC4, vtable 0x008E9F98), clears global singleton DAT_0094F870.
    inline constexpr uintptr_t Camera_CameraGame_Destructor = 0x001a772c;

    // Per-frame wrapper around the save state machine. Prepares context, calls the dispatcher, then executes a virtual callbac
    inline constexpr uintptr_t Save_SaveSystemPerFrameTick = 0x001af1d8;

    // Generic low-level file reader. Implements the full open → seek → read → verify → close cycle against the nn::fs API. Ret
    inline constexpr uintptr_t Save_ReadSaveFileRaw = 0x001b8b9c;

    // Mounts the save data archive via nn::fs using the "data:" virtual drive. Sets a global busy flag before mounting. Return
    inline constexpr uintptr_t Save_MountSaveArchive = 0x001b927c;

    // Pre-flight check before reading gardenplus.dat. Verifies the save archive is accessible and mounts "data:" if needed. Re
    inline constexpr uintptr_t Save_CheckSaveMount = 0x001b9428;

    // Reads the entire gardenplus.dat save file into the runtime save buffer.
    inline constexpr uintptr_t Save_LoadGardenPlusFile = 0x001b96c8;

    // Loads Bg/Data/idr_jmp.bin (245760 bytes, 96 indoor rooms x 2560 bytes) via resource loader.
    inline constexpr uintptr_t Town_LoadIdrJmp = 0x001c1e7c;

    // Loads Bg/Data/grd_jmp.bin (678400 bytes, 265 outdoor acres x 2560 bytes) via resource loader.
    inline constexpr uintptr_t Town_LoadGrdJmp = 0x001c1ee0;

    // Returns pointer to 2560-byte height/collision tile block for outdoor acre (<0x109) or indoor room (>=0x109).
    inline constexpr uintptr_t Town_GetAcreJmpDataPointer = 0x001c1ff4;

    // Central actor engine registration initializing 669 actors, meta array 0x00952FB0, factory array 0x00954DA4
    inline constexpr uintptr_t Actor_RegisterAllActors = 0x001D3594;

    // This function implements a state machine for resource loading. It manages the transition from raw data loading to struct
    inline constexpr uintptr_t Save_DispatchSaveLifecycle = 0x001d3748;

    // Per-tick dispatcher for the save system state machine. Extracts state bits [1:5] from param3 (uVar4 = param3 & 0x3e) and
    inline constexpr uintptr_t Save_DispatchSaveLoadStateMachine = 0x001d3d3c;

    // Binds NPC voice emitter to actor transform and initializes phonetic playback state
    inline constexpr uintptr_t SoundObjNpc_Init = 0x001D9CC4;

    // Synthesizes Animalese speech modulating sound effect 0x01000565 across 13 chromatic pitch semitones
    inline constexpr uintptr_t SoundObjNpc_UpdateVoiceSynthesis = 0x001D9E6C;

    // Minimal constructor - zeroes 3 uint32 fields and 1 uint16 field at offset +0x22, then calls FUN0027a490.
    inline constexpr uintptr_t Core_ConstructSmallMapStateObject = 0x001e0340;

    // Checks if current in-game time has crossed turnip price period boundary and triggers price re-evaluation
    inline constexpr uintptr_t Shop_Turnip_CheckPriceExpiry = 0x001E423C;

    // Calculates target timestamp for 9:00 AM morning and 12:00 PM afternoon turnip price shifts
    inline constexpr uintptr_t Shop_Turnip_CalculateNextPriceTime = 0x001E42BC;

    // Copies 640-byte (0x280) catalog record including 386-byte unlocked item bitmask and recent orders
    inline constexpr uintptr_t Shop_Catalog_CopyPlayerRecord = 0x001E4370;

    // Scans and compacts active player catalog records across up to 80 storage slots in save file
    inline constexpr uintptr_t Shop_Catalog_CompactPlayerRecords = 0x001E4454;

    // Initializes daily floor display items and marks purchased items with sold out sign 0x2083
    inline constexpr uintptr_t Shop_InitDailyStock = 0x001E4718;

    // Processes floor item purchase decrements daily stock count and places 0x2083 or 0x2086 sold out marker
    inline constexpr uintptr_t Shop_BuyDisplayItem = 0x001E4CF4;

    // Applies store upgrade sets new tier index resets renovation timer and reallocates daily inventory slots
    inline constexpr uintptr_t Shop_ApplyTierUpgrade = 0x001E4EC8;

    // Deducts purchase amount from remaining upgrade quota and evaluates spending and days-open thresholds from 0x0088E5E4 and 0x0088E5F8 to advance store tier
    inline constexpr uintptr_t Shop_AddSpendingAndCheckUpgrade = 0x001E5218;

    // Records store spending transaction updates save buffer and triggers town persistence
    inline constexpr uintptr_t Shop_RecordPurchase = 0x001E5494;

    // Formats and posts store renovation and renewal announcement on town bulletin board using BBS_Kodanuki strings
    inline constexpr uintptr_t Shop_PostRenewalBbsNotice = 0x001E5628;

    // Initializes the entire weather system: loads all four shaders, then populates a set of weather data tables from an exter
    inline constexpr uintptr_t Weather_InitializeWeatherSystem = 0x001e5bc8;

    // Queries a 4-byte property from the 23-period season parameter table (DAT_00951138, 0x28 bytes per period).
    inline constexpr uintptr_t Weather_GetSeasonParameter = 0x001e5eb0;

    // Per-frame tick that throttles weather parameter updates to every 300 frames (~5 seconds at 60fps). When the counter expi
    inline constexpr uintptr_t Weather_PeriodicWeatherUpdate = 0x001e5ef4;

    // Queues screen color flash overlay into 5-slot queue DAT_00951130 / DAT_009aa64c
    inline constexpr uintptr_t Weather_TriggerScreenFlash = 0x001E6304;

    // Per-frame weather update. Reads current and next weather state indices from a time/date object, interpolates all weather
    inline constexpr uintptr_t Weather_InterpolateWeatherEnvironment = 0x001e63dc;

    // Blends up to 10 weighted sky color layers and pushes the results as GPU uniforms to PICA200. This is the per-frame sky r
    inline constexpr uintptr_t Weather_CompositeSkyColors = 0x001e6fe0;

    // Interpolates wind speed direction wave frequency and sway amplitude
    inline constexpr uintptr_t Weather_UpdateIslandWeatherEnvironment = 0x001e7618;

    // Returns active wind direction angle float
    inline constexpr uintptr_t Weather_GetActiveWindDirection = 0x001e7df8;

    // Updates 5 active wind gust slots with attack/peak/decay triangle curves
    inline constexpr uintptr_t Weather_UpdateWindGustsAndHarmonics = 0x001e7e98;

    // Maps (weathertype, periodindex) → groupindex into EnvironmentParameter.bin.
    inline constexpr uintptr_t Weather_ResolveWeatherGroupIndex = 0x001e82e0;

    // Called on weather state transitions (not periodically). Resets weather object fields, sets cloud parameters, then calls
    inline constexpr uintptr_t Weather_ImmediateWeatherStateUpdater = 0x001e8518;

    // Vtable slot +0x58: sets fish species byte (+0xC9) from actor spawn parameter (+0x08) and delegates to model setup (+0x94).
    inline constexpr uintptr_t Actor_AcFish_SetupSpecies = 0x001e8cf8;

    // Vtable slot +0x5C: thunk forwarding to model animation initialization slot +0x98.
    inline constexpr uintptr_t Actor_AcFish_Vtbl23 = 0x001e8d1c;

    // Ticks reel-in reaction timer. If player fails to press A before timer expires, fish transitions to Escape state.
    inline constexpr uintptr_t Fish_AcFsFdShadow_StateHit_Update = 0x001e9e68;

    // Evaluates 20%-per-nibble bite formula: P(Bite) = nibble_count * 20%. Nudges bobber on fail, bites on success.
    inline constexpr uintptr_t Fish_AcFsFdShadow_StatePick_Update = 0x001ea010;

    // Submerges bobber underwater, triggers splash SFX, and computes frame reel-in reaction window (seconds * 30.0).
    inline constexpr uintptr_t Fish_AcFsFdShadow_StateHit_Enter = 0x001eb5e4;

    // Enters Pick state: orients fish shadow towards detected player fishing bobber.
    inline constexpr uintptr_t Fish_AcFsFdShadow_StatePick_Enter = 0x001eb920;

    // Increases swimming speed by 3x and plots escape trajectory away from player before entity despawn.
    inline constexpr uintptr_t Fish_AcFsFdShadow_StateEscape_Enter = 0x001ebc08;

    // 12-state fish AI state machine dispatch and Euclidean player-distance check for running footstep spooking.
    inline constexpr uintptr_t Fish_AcFsFdShadow_UpdateSwimmingAI = 0x001ec774;

    // Vtable slot +0x7C: queries frustum visibility check at vtable +0x54 and writes result byte into actor visibility flag (+0xA8).
    inline constexpr uintptr_t Actor_AcObjectBase_UpdateVisibility = 0x001f3ce4;

    // Vtable slot +0x4C: base virtual post-init hook (empty default implementation).
    inline constexpr uintptr_t Actor_AcObjectBase_Vtbl19_Noop = 0x001f3d04;

    // Vtable slot +0x54: tests actor position against distances to 4 active players, or falls back to 6-plane view frustum culling.
    inline constexpr uintptr_t Actor_AcObjectBase_CheckFrustumVisibility = 0x001f3d08;

    // Vtable slot +0x50: base virtual post-physics hook called by tick loop (empty default implementation).
    inline constexpr uintptr_t Actor_AcObjectBase_Vtbl20_Noop = 0x001f3e48;

    // Vtable slot +0x6C: base virtual hook called during entity initialization (empty default implementation).
    inline constexpr uintptr_t Actor_AcObjectBase_Vtbl27_Noop = 0x001f4a8c;

    // Vtable slot +0x80: updates planar X/Z velocity vector (+0x60, +0x68) from facing angle (+0x3A) and forward speed (+0x40).
    inline constexpr uintptr_t Actor_AcObjectBase_UpdateVelocityFromFacing = 0x001f4a90;

    // Draw dispatch: invokes model component draw (+0x18) and renders dynamic ground shadow ellipse via FUN_006EE3CC.
    inline constexpr uintptr_t Actor_AcObjectBase_Draw = 0x001f4b0c;

    // Velocity integration (pos += vel), ground elevation clamping via Town_SampleFlatGroundHeight, and affine model transform calculation.
    inline constexpr uintptr_t Actor_AcObjectBase_UpdatePhysics = 0x001f4b94;

    // Vtable slot +0x60: base virtual pre-physics tick hook called by main loop (empty default implementation).
    inline constexpr uintptr_t Actor_AcObjectBase_Vtbl24_Noop = 0x001f4cc0;

    // Two-phase initialization of world entity: calculates acre coordinates (X/Z / 256), samples terrain elevation, registers in spatial acre grid.
    inline constexpr uintptr_t Actor_AcObjectBase_Init = 0x001f4cc4;

    // Per-frame entity tick: resets visual offset, executes behavior state machine (+0x60), updates physics/movement (+0x64), and calls post-update hook (+0x50).
    inline constexpr uintptr_t Actor_AcObjectBase_Tick = 0x001f4de8;

    // Vtable slot +0x18: per-frame execution hook updating behavior state (+0x5C), model component (+0x0C), and animation timer (+0x28).
    inline constexpr uintptr_t Actor_AcObjectBase_Update = 0x001f4e6c;

    // Constructs 4x3 affine transform matrix from position Vector3 and applies XYZ Euler rotation angles via trigonometric LUT.
    inline constexpr uintptr_t Actor_AcObjectBase_BuildMatrix = 0x001f4ebc;

    // Vtable slot +0x78: computes rolling cylinder world curvature for actor planar coordinates and writes pitch tilt angle (+0x8A).
    inline constexpr uintptr_t Actor_AcObjectBase_ApplyWorldCurvature = 0x001f4ff0;

    // Deleting destructor for AcObjectBase. Invokes Actor_Actor_Dtor and deallocates instance memory via operator delete.
    inline constexpr uintptr_t Actor_AcObjectBase_Dtor = 0x001f50c0;

    // Generates 60-byte minute strike bitmap at +0x13 in thunderstorm; seeds Xorshift128 PRNG with date and TownID (+0x621b8) and spaces strikes by 3..9 min intervals.
    inline constexpr uintptr_t Weather_BsThunderMgr_GenerateMinuteStrikes = 0x001FE740;

    // Evaluates current second against bitmap, flashes screen, and plays indoor/outdoor thunder SE
    inline constexpr uintptr_t Weather_BsThunderMgr_TickLightning = 0x001FE8DC;

    // Initializes BsThunderMgr actor (size 0x64, vtable 0x008EC120)
    inline constexpr uintptr_t Weather_BsThunderMgr_Init = 0x001FE9F0;

    // Master factory dispatcher (dFieldFactory.cpp) that instantiates the appropriate FieldBuilder (VillagePrologueBuilder, MuseumBuilder, CampNpcBuilder, etc.) based on game state flags.
    inline constexpr uintptr_t Town_FieldFactory_CreateBuilderForState = 0x00200d34;

    // Resolves an Acre Category byte into a random 16-bit Acre Model ID matching that category via XorShift128.
    inline constexpr uintptr_t Town_ResolveAcreCategoryToModelId = 0x0020201c;

    // Initializes waterfall sound emitter with SFX ID 0x01000786
    inline constexpr uintptr_t SoundObjFall_Init = 0x0020AFE0;

    // Updates 3D positional panning and distance attenuation for waterfall roar 0x01000786
    inline constexpr uintptr_t SoundObjFall_Update = 0x0020B0FC;

    // Initializes 8 equipped item slots at +0x000A, sets equip flag to 1, and initializes default eye color to 2.
    inline constexpr uintptr_t Player_ConstructDefaultProfile = 0x0020c528;

    // Updates rain particle simulation state
    inline constexpr uintptr_t Weather_UpdateRainParticles = 0x00229684;

    // Calculates active rain particle count (32 for light, 128 for storm) with 30s linear crossfade
    inline constexpr uintptr_t Weather_BsWeatherRain_UpdateParticles = 0x00229D10;

    // Updates snow particle simulation state
    inline constexpr uintptr_t Weather_UpdateSnowParticles = 0x0022a9c8;

    // Calculates active snow particle count (100 for light, 400 for blizzard) with 30s linear crossfade
    inline constexpr uintptr_t Weather_BsWeatherSnow_UpdateParticles = 0x0022AFA0;

    // Performs periodic system tick sanity check via SVC 0x28 (svcGetSystemTick); verifies elapsed ticks against 0x5a threshold and updates save buffer on state change.
    inline constexpr uintptr_t Time_PeriodicTimerCheck = 0x0022eba4;

    // Evaluates player daily luck and checks lucky item (tag 0x98) in 16 pocket slots. Decrements odd/bad luck by 1 (e.g. 9->8) to negate negative effects. Evaluates Feng Shui (source 3).
    inline constexpr uintptr_t Player_EvaluateDailyLuckAndModifiers = 0x0023D5F0;

    // Computes daily luck category index (0..9) from player birthday month/day (Zodiac sign 0..11 via 0x0056AEE8), calendar date, and day-of-week indexing 70x12 matrix UNK_00880a64.
    inline constexpr uintptr_t Player_CalculateDailyLuckType = 0x0023D750;

    // Constructor for the SetDateTimeBg UI screen - the in-game date/time settings screen. Sets up UI components: input fields
    inline constexpr uintptr_t Time_SetdatetimebgConstructor = 0x00244884;

    // Initializes river positional sound emitter and allocates audio stream
    inline constexpr uintptr_t SoundObjRiver_Init = 0x00246938;

    // Culls river audio beyond 300 units and tracks nearest orthogonal point on river spline for 3D panning
    inline constexpr uintptr_t SoundObjRiver_UpdatePositionAndPanning = 0x002469C8;

    // Halts river audio stream and releases voice handle
    inline constexpr uintptr_t SoundObjRiver_StopAndRelease = 0x00246B94;

    // Initializes 6 PWP construction slots, zeroes built count, and sets max project limit (0x1E = 30)
    inline constexpr uintptr_t PWP_InitSaveBlock = 0x0024DBC4;

    // Adds newly suggested project ID to player 40-byte unlocked project buffer if not duplicate
    inline constexpr uintptr_t PWP_UnlockProject = 0x0024DD34;

    // Marks PWP active, stores 0x2E placement metadata, registers world collision, and updates state
    inline constexpr uintptr_t PWP_ValidateAndPlaceProject = 0x0024DF60;

    // Evaluates Lloid gyroid Bell donations against project total cost and triggers completion
    inline constexpr uintptr_t PWP_CheckDonationComplete = 0x0024E0D8;

    // Loads 80-byte (0x50) physics and behavior record from table 0x0086773C for insect species (0..71).
    inline constexpr uintptr_t Insect_AcInsectFieldBase_LoadSpeciesParams = 0x0024f314;

    // Queries cumulative probability table for river/ocean based on current time/date and spawns fish species.
    inline constexpr uintptr_t Fish_BsFishFieldMgr_SelectAndSpawnFish = 0x002526a0;

    // Enforces 8-fish maximum concurrency in town (river + ocean < 8) and ticks spawn timer.
    inline constexpr uintptr_t Fish_BsFishFieldMgr_TickSpawns = 0x00253a08;

    // Packs 6-byte state into one of 8 active fish slots ('T'..'['), packing 10-bit world X/Z coordinates.
    inline constexpr uintptr_t Fish_BsFishFieldMgr_AllocateFishSlot = 0x00253f54;

    // Main update tick for fish manager: processes active fish pool and checks player bobber proximity.
    inline constexpr uintptr_t Fish_BsFishFieldMgr_UpdateFishLoop = 0x002554a4;

    // Ticks active swimming fish shadow slots in river and ocean, updating spatial lifetime ticks
    inline constexpr uintptr_t Item_BsFishFieldMgr_Update = 0x00255500;

    // Constructs BsFishFieldMgr with 8 active swimming fish slots (0x18 each) and 15 sub-manager slots
    inline constexpr uintptr_t Item_BsFishFieldMgr_ctor = 0x0025597C;

    // Updates confetti/paper particle simulation state
    inline constexpr uintptr_t Weather_UpdatePaperParticles = 0x002663f0;

    // Master town generation driver for Rover: loads 56 templates from sea_side_*.bin and loops until 4 valid layouts are generated.
    inline constexpr uintptr_t Town_GenerateTownOptions_Main = 0x0027c2cc;

    // Async resource loader: loads Bg/Outdoor/Textures/GrassBaldness.bcres and then kicks off async loads of TemplateData/vill
    inline constexpr uintptr_t Town_LoadVillageTemplateResources = 0x0027c56c;

    // 3-state candidate layout generator: validates 1 Station, 1 Town Hall, 1 Plaza Tree, 5 Villagers, and 1 Re-Tail.
    inline constexpr uintptr_t Town_GenerateTownLayout_4Options = 0x0027c8fc;

    // Initializes 4 candidate seeds and sets 50/50 ocean side parity (2 west, 2 east) for Rover map options.
    inline constexpr uintptr_t Town_InitRover4LayoutSeedsAndSeaSides = 0x0027d314;

    // State machine dispatcher with a save write path. At case 1, calls FUN00300fdc to access the save buffer - likely the wri
    inline constexpr uintptr_t Save_DispatchSaveWriteStateMachine = 0x0028de1c;

    // Applies sun rotation angle and time-of-day shadow elongation / shear matrix to object shadow projection.
    inline constexpr uintptr_t Gfx_Shadow_ApplyDeformationMatrix = 0x0028ec28;

    // Updates cherry blossom sakura particle simulation
    inline constexpr uintptr_t Weather_UpdateSakuraParticles = 0x002960d0;

    // Ticks insect spawn countdown timer at +0x11fc; reloads from +0x11f8 and triggers insect spawn attempt.
    inline constexpr uintptr_t Insect_BsInsectFieldMgr_TickSpawnTimer = 0x002ab3c0;

    // Checks rain and snow weather flags; automatically despawns flying ('A') and ground ('F'/'G') insects.
    inline constexpr uintptr_t Insect_BsInsectFieldMgr_CheckWeatherDespawn = 0x002abfe0;

    // Synchronizes 12 insect slots (H..S) with active actors and despawns species mismatches.
    inline constexpr uintptr_t Insect_BsInsectFieldMgr_SyncSlotsAndDespawnMismatch = 0x002ac170;

    // Every 11 frames (+0x1205) calculates squared distance to all 4 players; triggers scare vtable[0xb0] if < scare_radius^2.
    inline constexpr uintptr_t Insect_BsInsectFieldMgr_CheckPlayerProximityAndScare = 0x002ac5e0;

    // Main update tick for insect manager: manages 12 concurrent slots ('H'..'S') and updates active bug AI.
    inline constexpr uintptr_t Insect_BsInsectFieldMgr_UpdateBugLoop = 0x002acb7c;

    // Constructs BsInsectFieldMgr with 12 normal slots (0x144 each) and 2 special event slots (wasps/ants)
    inline constexpr uintptr_t Item_BsInsectFieldMgr_ctor = 0x002AD780;

    // Virtual method slot 9 of BsLightPointFix (address was previously recorded incorrectly as mid-body 0x002adcc8 in 2026-09-07 audit).
    inline constexpr uintptr_t Core_BsLightPointFix_Vtbl09 = 0x002adc10;

    // AUDIT 2026-09-07: address is mid-body of Core_BsLightPointFix_Vtbl09 (entry 0x002adc10), not a function start. Description was fabricated. Likely real function: 0x002acb7c Insect_BsInsectFieldMgr_UpdateBugLoop -- needs confirmation before reuse.
    inline constexpr uintptr_t Item_BsInsectFieldMgr_Update = 0x002ADCC8;

    // Constructs drag-and-drop item swap actor
    inline constexpr uintptr_t UI_BsMenuItemChange_ctor = 0x002af92c;

    // State machine (states 0-10) that loads and initialises the Town Map menu screen (Nook's Homes / Town Hall bulletin board
    inline constexpr uintptr_t Town_InitBsMenuMapVillage = 0x002b32f4;

    // Looks up the single named layout pane "Pmp00" within the loaded mapvillage.arc layout (state 8 of FUN002b32f4's init sta
    inline constexpr uintptr_t Town_LookupTownMapPane = 0x002b385c;

    // Initializes 10484-byte 2F custom exhibition block at +0x502BC (4 rooms x 2520B furniture + 54B titles)
    inline constexpr uintptr_t Museum_InitCustomExhibitions = 0x002BF46C;

    // Inserts item into first available empty pocket slot
    inline constexpr uintptr_t Player_Inventory_AddItemToFirstEmptySlot = 0x002bf818;

    // Sets item in player pockets slot 0..15 with change notification
    inline constexpr uintptr_t Player_Inventory_SetSlotItem = 0x002bf9d0;

    // Deposits cash into wallet (up to 99,999 Bells). Spawns 0x2117 Bell Bag item into pockets on overflow.
    inline constexpr uintptr_t Player_Inventory_DepositBellsWithOverflow = 0x002bfae0;

    // Evaluates player bug net swing collision sphere against insect collision radius.
    inline constexpr uintptr_t Insect_AcInsectFieldFly_CheckNetCatchOverlap = 0x002c28b4;

    // Adjusts flying bug flight altitude relative to sampled terrain elevation and flower attachment.
    inline constexpr uintptr_t Insect_AcInsectFieldFly_UpdateAltitude = 0x002c2d94;

    // Generates 60-minute shooting star spawn bitmap and caches hour timestamp
    inline constexpr uintptr_t Weather_BsShootingStarMgr_GenerateMinuteSchedule = 0x002C9334;

    // Searches 4 shooting star slots for available channel and activates star
    inline constexpr uintptr_t Weather_BsShootingStarMgr_SpawnStar = 0x002C9488;

    // Updates directional transform matrix for shooting star particle emitters
    inline constexpr uintptr_t Weather_BsShootingStarMgr_UpdateStarMatrix = 0x002C965C;

    // Checks visible star arc during player wish, emits sparkles, and plays 0x01000571
    inline constexpr uintptr_t Weather_BsShootingStarMgr_TryWish = 0x002C9850;

    // Initializes 4 star streak slots and positional audio emitters
    inline constexpr uintptr_t Weather_BsShootingStarMgr_Init = 0x002C9964;

    // Updates active star streaks, audio chime 0x01000570, and lifetime timers
    inline constexpr uintptr_t Weather_BsShootingStarMgr_Update = 0x002C9AAC;

    // Constructs BsShootingStarMgr actor (size 0x3A4, vtable 0x008F1410)
    inline constexpr uintptr_t Weather_BsShootingStarMgr_ctor = 0x002C9E74;

    // Larger sibling of FUN0027c56c: same grass-baldness/village-template setup, then loops 18 times (uVar15 <= 0x11, i.e. ind
    inline constexpr uintptr_t Town_VillageIslandTemplateResourceLoader = 0x002ca040;

    // Thin wrapper. Reads /exhibition.dat into the buffer pointed to by param1.
    inline constexpr uintptr_t Save_ReadExhibitionFile = 0x002cd508;

    // C++ placement constructor for a POD (no vtable) sub-object inside the FUN005ca4f4 save-buffer construction chain. Called
    inline constexpr uintptr_t Town_ConstructFieldTownObject = 0x002d457c;

    // Calculates interior ambient lighting RGBA color from 12 short coefficients at +0x00..+0x17 and stores 4 bytes into +0x1A..+0x1D
    inline constexpr uintptr_t Town_HouseCalculateRoomLightingColor = 0x002d4bdc;

    // Scans 10x10 floor grid (+0x62) and 8x8 grid (+0x1F2) using occupancy bitmask (+0x22), tallies 10 furniture categories into +0x00..+0x13
    inline constexpr uintptr_t Town_HouseScanRoomFurnitureCategories = 0x002d4d24;

    // Initializes single 770-byte project slot with 10x10 collision grid and 8x8 placement grid
    inline constexpr uintptr_t PWP_InitProjectSlot = 0x002D4F24;

    // True Animalese speech synthesis core triggering SFX 0x01000565 with 13 discrete pitch semitones and dynamic pitch shifting
    inline constexpr uintptr_t SoundObjNpc_PlayAnimalesePhoneme = 0x002E8108;

    // Initializes 18,508-byte PWP save region (4 PWPSaveBlock instances)
    inline constexpr uintptr_t Save_InitPublicWorksBlock = 0x002EBD84;

    // Handles state transitions for a game object. Checks active state via vtable calls, updates state tracking fields at offs
    inline constexpr uintptr_t Time_HandleStateTransition = 0x002f72bc;

    // Flushes a pending state transition in a state slot object. If a transition is pending (+4 != 0), processes it and resets
    inline constexpr uintptr_t Core_FlushPendingStateTransition = 0x002f744c;

    // Releases an object stored in a slot by calling its destructor via vtable +0x10, then nulls the pointer. Identical patter
    inline constexpr uintptr_t Core_ReleaseVtableObject = 0x002f7510;

    // Checks and clears dirty flag pair in state machine
    inline constexpr uintptr_t Core_DirtyFlagCheckAndClear = 0x002f753c;

    // Returns the current state index of a global game object. This is a simple getter - no logic, no RNG. The byte at offset
    inline constexpr uintptr_t Core_GetStateIndex = 0x002f755c;

    // Checks whether specific bits (defined by mask) are set in a static flag table, at position index. Returns 1 if the flags
    inline constexpr uintptr_t Core_CheckStateFlag = 0x002f7574;

    // Generic backward iterator that calls a function pointer on each element from last to first. Used as the destructor patte
    inline constexpr uintptr_t Core_DestructorBackwardIterator = 0x002f7740;

    // Standard ARM EABI optimized strcmp implementation (word-aligned fast path zero byte detection).
    inline constexpr uintptr_t Core_Strcmp = 0x002FA6F8;

    // Standard ARM EABI 64-bit logical left shift helper (__aeabi_llsl); used for ROL32 balance obfuscation
    inline constexpr uintptr_t Core_Bitwise_ShiftLeft64 = 0x002FAAC0;

    // c int FUN002faec0(void) { FUN00606c24(); FUN006064bc(); return DAT002faedc + 0x80; }
    inline constexpr uintptr_t Core_ErrorAbortHandler = 0x002faec0;

    // Calculates pointer to 4-byte furniture slot in 16x16 grid: base + (y & 0xF) * 64 + (x & 0xF) * 4
    inline constexpr uintptr_t Town_HouseGetGridTileOffset = 0x002faf04;

    // c undefined4 FUN002fb34c(void) { return DAT002FB358; }
    inline constexpr uintptr_t Save_GetSaveBufferPointer = 0x002fb34c;

    // Returns the global time object pointer stored at DAT002FB3A4. This is a singleton getter - the actual object is initiali
    inline constexpr uintptr_t Time_GetTimeSingletonPrimary = 0x002fb39c;

    // c int FUN002fb860(void) { FUN00606c24(); FUN006064bc(); // pre-check, same as FUN00300fdc pattern return DAT002fb880 + 0
    inline constexpr uintptr_t Core_GetSmallMapStateObject = 0x002fb860;

    // Checks if an item slot is empty: return (*param_1 & 0x7FFF) == 0x7FFE
    inline constexpr uintptr_t Item_Slot_IsEmpty = 0x002fcb84;

    // Reads byte +0x0A from Item.bin 30-byte record (via Item_GetParamRecord). Validates range <= 0x9A, returning category byte (e.g. 0x40/0x3C for flowers).
    inline constexpr uintptr_t Item_GetCategoryFromRecord = 0x002fcbc4;

    // Checks if item slot holds furniture multi-tile marker: (*param_1 & 0x7FFF) == param_2 (0x7FF8..0x7FFB for 4 orientations)
    inline constexpr uintptr_t Item_Slot_IsOrientationMarker = 0x002fcbe8;

    // Extracts bit 15 (*(ushort*)(param_1 + 2) >> 0xF) of town tile attribute word, indicating whether flower tile was watered today.
    inline constexpr uintptr_t Town_FloraTile_GetWateredFlag = 0x002fcc00;

    // Core heap allocator operator new(size, heap, align) delegating to sead::Heap::alloc.
    inline constexpr uintptr_t Core_HeapAllocate = 0x002fd108;

    // Converts two time objects to 64-bit millisecond timestamps via FUN001296BC, subtracts them, and divides by a period leng
    inline constexpr uintptr_t Time_CalculateSignedPeriodDelta = 0x002fd4a0;

    // Zero-initialises and constructs a 640-byte (0x280) save sub-struct. Called 10+1 times per player region by FUN006f4234.
    inline constexpr uintptr_t Save_ConstructPlayerSubStruct640B = 0x002ff304;

    // Scans 16x16 tile grid of an acre: advances sapling stages 0..3, wilts unwatered flowers, breeds hybrids.
    inline constexpr uintptr_t Town_ProcessFloraTileGrid = 0x002ffd1c;

    // Second getter for the gardenplus.dat runtime buffer. Calls FUN006064bc as a pre-flight check before returning the buffer
    inline constexpr uintptr_t Save_GetSaveBufferWithPreCheck = 0x00300fdc;

    // Called from FUN005c9a24 (villager slot reader) as the per-slot gate that decides whether a villager slot is occupied/val
    inline constexpr uintptr_t Town_CheckVillagerSlotValidity = 0x00301ebc;

    // Encrypts ABD bank balance into 8-byte player struct (+0x6B8C). Generates random 16-bit key, random shift (0..25), applies ROL32(shift + 4), and writes checksum with constant 0xBA.
    inline constexpr uintptr_t Player_Abd_SetBalance = 0x003035C4;

    // Decrypts obfuscated ABD savings balance from 8-byte player struct (+0x6B8C). Validates checksum with 0xBA, applies ROL32(28 - shift), and subtracts (key + 0x8F187432).
    inline constexpr uintptr_t Player_Abd_GetBalance = 0x00303700;

    // Initialises a different-typed object at offset +0x1b80 within the player region. Called once per player by FUN006f4234 a
    inline constexpr uintptr_t Player_ConstructPlayerTailObject = 0x00303d80;

    // Thunk redirecting to Save_AllocateAndConstructSaveBuffer (0x005c9dd4)
    inline constexpr uintptr_t Save_Thunk_AllocateAndConstructSaveBuffer = 0x00304f70;

    // Returns pointer to 770-byte (0x302) room record (+0x18) for given room index (0..5: Main, 2F, Basement, Right, Left, Back)
    inline constexpr uintptr_t Town_HouseGetRoomSubObject = 0x003051D8;

    // Checks whether house room slot is constructed (status byte at +0x1E != 1)
    inline constexpr uintptr_t Town_HouseCheckRoomExists = 0x003051F8;

    // Calls Player_Abd_DepositClamped on player account (+0x6B8C) with hardcoded max limit of 999,999,999 Bells.
    inline constexpr uintptr_t Player_Abd_AddInterest = 0x00305AD8;

    // Reads a single byte from the main game state object at a fixed offset. Used as a condition gate in FUN0062eee8 - if resu
    inline constexpr uintptr_t Core_ReadGameStateFlag = 0x0030601c;

    // Queries active player slot index (0..3) from save/world manager singleton.
    inline constexpr uintptr_t Player_GetActivePlayerIndex = 0x00306038;

    // Initializes an individual 9,496-byte villager save record (furniture, letters, 4 player relation records)
    inline constexpr uintptr_t Save_InitSingleVillagerRecord = 0x00308D08;

    // Normalizes a date object in-place. Called by FUN0062EF1C on both the input date and the current time before comparison.
    inline constexpr uintptr_t Time_NormalizeDate = 0x00308f5c;

    // Thunk redirecting to weather type calculation
    inline constexpr uintptr_t Weather_Thunk_ResolveWeatherType_Alt = 0x0030c2c8;

    // Returns 1-byte tool/equipment subtype (0..0x31) from Item.bin record offset +0x0F (e.g. 2=Axe, 3=Rod, 4=Net, 5=Shovel, 6=Can, 7=Dandelion, 8=Umbrella, 10=Slingshot, 14=Balloon, 16=Drink, 30=Wetsuit, 43=KingTutMask).
    inline constexpr uintptr_t Item_GetEquipSubtype = 0x003117e8;

    // Adds signed offsets (year/month/day/hour) to a date struct in-place. Uses 64-bit arithmetic internally for overflow hand
    inline constexpr uintptr_t Time_DateOffsetCalculator = 0x00312a5c;

    // The "normal path" period calculator. Copies the input date, shifts it back by 6 months via FUN00312a5c, then falls throu
    inline constexpr uintptr_t Time_ShiftDateMinus6Months = 0x0031872c;

    // Takes (buffer_ptr, size, initial_crc=0xffffffff). Used across all save-buffer integrity checks.
    inline constexpr uintptr_t Save_CalculateCrc32_SaveBuffer = 0x00319340;

    // Sets or clears 1-bit tile occupancy in 16x16 short bitmap at (x, y, layer): if (val == 0) clear, else set
    inline constexpr uintptr_t Town_HouseSetTileBitmapBit = 0x003197cc;

    // Searches 16 pocket slots for first unoccupied entry and inserts item
    inline constexpr uintptr_t Player_Inventory_FindEmptySlotAndInsert = 0x00322118;

    // Directly writes 4-byte item descriptor and sets present flag in pockets
    inline constexpr uintptr_t Player_Inventory_WriteSlotDirect = 0x003221f8;

    // Stacks multi-quantity items into baskets of 10 or partial stacks in pockets
    inline constexpr uintptr_t Player_Inventory_InsertStackedItems = 0x00322314;

    // Destructor for wasp / bee swarm pursuer entity spawned from shaken trees.
    inline constexpr uintptr_t Insect_AcInsectFieldFlyPursue_Dtor = 0x0032c96c;

    // Closes 3DS IPC handles for HID user service and shared memory
    inline constexpr uintptr_t Core_Hid_Exit = 0x0035117c;

    // Initializes 3DS hid:USER service: maps shared memory and binds pointers for Buttons (+0x00) and Touch (+0xA8)
    inline constexpr uintptr_t Core_Hid_InitializeHidUser = 0x00351224;

    // Closes a kernel handle via svcCloseHandle (0x23) and zeroes the handle pointer
    inline constexpr uintptr_t Core_Hid_CloseHandle = 0x00351248;

    // Touchscreen coordinate filter and smoother with jitter deadzone filtering and polynomial t^16 falloff
    inline constexpr uintptr_t UI_Touch_FilterAndSmoothSample = 0x00351568;

    // Updates controller button state: computes held, trig (just pressed), and release (just released), and Circle Pad axes
    inline constexpr uintptr_t Core_Input_UpdateControllerState = 0x00353158;

    // Looks up cosine value from 16-bit angular index
    inline constexpr uintptr_t Math_CosIdx = 0x0047cf7c;

    // Looks up sine value from 16-bit angular index
    inline constexpr uintptr_t Math_SinIdx = 0x0047cfb4;

    // Processes a buffer using a 256-entry XOR lookup table. Applied to gardenplus.dat after raw read, before parsing. Returns
    inline constexpr uintptr_t Save_DecryptSaveXor = 0x0047dac0;

    // Lockless ring-buffer reader for 3DS Gamepad/Buttons entries from HID shared memory (+0x00)
    inline constexpr uintptr_t Core_Hid_ReadPadEntries = 0x00482de4;

    // Lockless ring-buffer reader for 3DS Touch Screen entries from HID shared memory (+0xA8), reading 6-byte records (x, y, touch)
    inline constexpr uintptr_t Core_Hid_ReadTouchEntries = 0x00483100;

    // Universal nw::g3d submesh draw call: reads shapeIndex (+0x18) to look up ResShapeData (+0xC8), reads materialIndex (+0x1C) to activate material (+0x164), renders shape via 0x0048D20C, and emits display list commands (+0x68, size +0x6C).
    inline constexpr uintptr_t Gfx_ResMesh_DrawMesh = 0x0048cf5c;

    // Checks SubMesh skinMode (+0x08 != 2) and emits PICA200 bone matrix uniform commands (0x02C0/0x02C1).
    inline constexpr uintptr_t Gfx_ResShape_EmitBoneMatrices = 0x0048d03c;

    // Binds shader program (0x00495F88), updates light/fog (0x0049555C), invokes material vtable +0x0C
    inline constexpr uintptr_t Gfx_RenderCtx_ApplyMaterial = 0x0049483c;

    // Emits PICA200 light commands (0=Dir, 1=Point, 2=Spot), packs half-float pos & 13-bit dir, uploads dist/spot LUTs
    inline constexpr uintptr_t Gfx_RenderCtx_EmitLightSource = 0x00494b10;

    // Loops active lights (0x00494B10), emits GPUREG 0x01C4 light env, fog color 0x00E0/0x00E1, and Fog LUT (slot 0x17)
    inline constexpr uintptr_t Gfx_RenderCtx_UpdateLightAndFog = 0x0049555c;

    // Copies vertex/geometry shader binary commands into GPU command buffer DAT_00973a7c
    inline constexpr uintptr_t Gfx_RenderCtx_BindShaderProgram = 0x00495f88;

    // Uploads PICA200 Fog LUT (0x00E6) or Fragment Lighting LUT (0x01C5) command list with DAT_00AE2F50 cache.
    inline constexpr uintptr_t Gfx_Pica200_UploadLutCommands = 0x00498274;

    // Initializes ResMaterialData array from CMDL (+0x284), sets dirty bit 0x80, and calls ResMaterial_ResolveTextureIndices
    inline constexpr uintptr_t ResModel_InitializeMaterials = 0x004A4670;

    // Loops 3 texture samplers (+0x274) in ResMaterialData and binds texture data when name matches candidate
    inline constexpr uintptr_t ResMaterial_BindTextureByName = 0x004A4B5C;

    // Loops over material texture samplers (+0x290 count, +0x294 array) and resolves texture indices by string name match
    inline constexpr uintptr_t ResMaterial_ResolveTextureIndices = 0x004A4C80;

    // Master initialization for ResModel: initializes skeleton (0x100), materials (0x80), and shapes (0x200), and validates polygon formats
    inline constexpr uintptr_t ResModel_Initialize = 0x004A4FFC;

    // Initializes ResShapeData geometry from CMDL (+0x288), calls ResShape_InitializeVertexBuffers and validates attribute formats
    inline constexpr uintptr_t ResShape_Initialize = 0x004A65C4;

    // Initializes 6 vertex stream buffers (+0x00 Pos, +0x04 Norm, +0x08 Tang, +0x0C Col, +0x10 UV0, +0x14 UV1) in ResShapeData
    inline constexpr uintptr_t ResShape_InitializeVertexBuffers = 0x004A7244;

    // Binds ResShape (shapeIndex at +0x18) and ResMaterial (matIndex at +0x1C) from ResModelData (+0xC8 shapes list, +0xC0 materials dict) and builds display list commands.
    inline constexpr uintptr_t ResMesh_Initialize = 0x004A8834;

    // Iterates models (+0xBC/+0xC0), shapes (+0xC4/+0xC8), and meshes (+0xB4/+0xB8) to initialize nw::g3d geometry.
    inline constexpr uintptr_t ResModel_InitializeSubsystems = 0x004A8E94;

    // Unwraps ResShader/ResMaterial wrapper (0x80000001 -> 0x80000002) to return raw material pointer.
    inline constexpr uintptr_t ResMaterial_ResolveMaterialObject = 0x004A9098;

    // Uploads up to 6 Fragment Lighting LUTs (slots 6=RR, 5=RG, 4=RB, 0=D0, 1=D1, 3=FR) and emits 0x01D0..0x01D2
    inline constexpr uintptr_t Gfx_Material_UploadLightingLuts = 0x004b06e4;

    // Packs PICA200 vertex attribute buffer formats and fixed attributes (registers 0x0202, 0x02BB, 0x0205) into GPU command list.
    inline constexpr uintptr_t Gfx_Pica200_BuildAttribGpuCommands = 0x004b0fb0;

    // Emits PICA200 AlphaTest (0x0104), Blend (0x0100..0x0102), ColorOp (0x0111) and dispatches TEV stage setup.
    inline constexpr uintptr_t Gfx_Material_EmitFragOpAndTev = 0x004b7554;

    // Emits PICA200 blend factors/equation (0x0100, 0x0101) or logic op (0x0102) from material blend descriptor.
    inline constexpr uintptr_t Gfx_Material_EmitBlendCommands = 0x004b7c70;

    // Packs up to 6 PICA200 TevStage combiners (0xC0..0xF8), buffer color (0xFD), and buffer update (0xE0).
    inline constexpr uintptr_t Gfx_Material_EmitTevStages = 0x004b8480;

    // Cyclic UV texture animation frame wrapping using fmodf and floorf
    inline constexpr uintptr_t Gfx_Anim_WrapFrameLoop = 0x004d3b60;

    // Non-cyclic animation frame clamping between start and end frames
    inline constexpr uintptr_t Gfx_Anim_ClampFrame = 0x004d3bec;

    // Relocates and decodes SKLA skeletal bone animation channels and Hermite splines
    inline constexpr uintptr_t Animation_EvaluateSkeletalTrack = 0x004d4220;

    // Stores binary BCFNT file pointer and resource context pointer into ResFontBase instance
    inline constexpr uintptr_t Font_ResFontBase_SetResourcePointers = 0x004D7158;

    // Unpacks and relocates BCFNT binary sections (FINF TGLP CWDH CMAP GLGR) changing magic from CFNT to CFNU
    inline constexpr uintptr_t Font_ResFont_RelocateBcfnt = 0x004D7D38;

    // Searches BCFNT for TGLP section and returns texture sheet buffer allocation size (sheet_count * 20 bytes)
    inline constexpr uintptr_t Font_ResFont_GetTextureSheetArraySize = 0x004D7F10;

    // Migrates furniture along expanding walls based on room index (0..5) and target tier (3=6x6, 4=8x8), shifting coordinates via FUN_0016daf8
    inline constexpr uintptr_t Town_HouseMigrateFurnitureOnExpansion = 0x004e6f80;

    // Builds MaterialAnim coordinator for UV texture animation
    inline constexpr uintptr_t Gfx_MaterialAnim_Build = 0x004eb9a0;

    // Binds loop mode callback (WrapFrameLoop vs ClampFrame) based on loop flag
    inline constexpr uintptr_t Gfx_Anim_BindLoopMode = 0x004ed9b0;

    // Sets animation playback speed rate at offset +0x40
    inline constexpr uintptr_t Gfx_Anim_SetFrameRate = 0x004eda00;

    // Advances animation frame by delta with dirty flag tracking
    inline constexpr uintptr_t Gfx_Anim_AdvanceFrame = 0x004eda24;

    // Sets PICA200 TevStage (0..5) Constant Color in Material/TexEnv (+0x74 float and +0xe8 uint32, marks dirty +0x2c8)
    inline constexpr uintptr_t Gfx_SetTevStageConstantColor = 0x004F1C68;

    // Converts 4 RGBA uint8 bytes (0..255) to float and calls Gfx_SetTevStageConstantColor for specified stage
    inline constexpr uintptr_t Gfx_SetTevStageConstantColorRgbaBytes = 0x004F1DA0;

    // Wraps ResMaterial_BindTextureByName for material pointer with texture name and texture data pointers
    inline constexpr uintptr_t ResMaterial_BindTexture = 0x004F1F48;

    // Fetches 12-byte metadata entry for given actor index (bounds-checked against 669)
    inline constexpr uintptr_t Actor_GetActorMetaByIndex = 0x0051FD40;

    // Invokes 8-byte entry factory/constructor method from 0x00954DA4 for given actor index
    inline constexpr uintptr_t Actor_InvokeFactoryByIndex = 0x0051FD74;

    // Invokes 8-byte factory destructor function at DAT_00974298[actorId * 8 + 4] to clean up actor
    inline constexpr uintptr_t Actor_InvokeDestructorByIndex = 0x0051fd88;

    // Stores master metadata table factory table and count (669) in actor registry
    inline constexpr uintptr_t Actor_SetRegistryPointers = 0x0051fda4;

    // Primary base constructor for AcObjectBase actors, initializes vtable 0x00902544 and runtime handle
    inline constexpr uintptr_t Actor_AcObjectBase_ctor = 0x00520ae4;

    // Loads software keyboard localized text swkbd.msbt and style RI.mstl based on active language index
    inline constexpr uintptr_t Msg_LoadSwkbdMsbt = 0x00523378;

    // Computes sun light direction, 16-bit binary shadow angle, and elongation factor from RTC hour and minute (quadrants 0..6h, 6..12h, 12..18h, 18..24h).
    inline constexpr uintptr_t Gfx_Shadow_UpdateSunDirectionByTime = 0x00528040;

    // Calculates cylinder curvature projection for fixed/isometric camera perspective without moving-camera offset.
    inline constexpr uintptr_t World_ApplyCylinderCurvatureFixedCamera = 0x0052ce50;

    // Dispatches cylinder curvature projection for outdoor town field, or passes through flat coordinates for indoor rooms.
    inline constexpr uintptr_t World_ApplyCylinderCurvatureToActor = 0x0052d244;

    // Loads 4 core BCFNT fonts (Garden_msg_size16 Garden_ruby Garden_no Garden_no_f16) from RomFS Font/
    inline constexpr uintptr_t Font_LoadCoreFonts = 0x0052D490;

    // Three-state asynchronous loader for BCFNT resource files from RomFS via nw::font::ResFont
    inline constexpr uintptr_t Font_ResFont_LoadFromRomfs = 0x0052D7C4;

    // Formats RomFS font path Font/%s.bcfnt and initializes 0x198-byte font descriptor struct
    inline constexpr uintptr_t Font_InitFontPathAndSpecifier = 0x0052D8B0;

    // Initializes 0x198-byte font slot descriptor and constructs nw::font::ResFont instance at +0x178
    inline constexpr uintptr_t Font_InitFontSlotDescriptor = 0x0052D964;

    // Resolves 3D model name in FgItemOutside/FgItemInside by indexing 12-byte table at 0x00877024 via drop type ID from Item.bin (+0x0B). Fallback is fg_apple_out.
    inline constexpr uintptr_t Item_ResolveDropModelName = 0x00535138;

    // Returns pointer to 30-byte item parameter record from Item/Param/Item.bin buffer (DAT_00a17390) for given itemIndex (DAT_00a17390 + itemIndex * 0x1E, bounds check < 0x172B).
    inline constexpr uintptr_t Item_GetParamRecord = 0x00535200;

    // Maps 16-bit Item ID to 3D model name string via DAT_00870950 table (itemIndex = (itemId & 0x7FFF) - 0x2000, bounds check < 0x172B), formats 'Item/Model/%s.bcres', and loads BCRES resource via 0x004ED5B4.
    inline constexpr uintptr_t Item_LoadModelByItemId = 0x005360b0;

    // Central master per-frame HID input poller for gamepad, circle pad, gyro, and touch screen
    inline constexpr uintptr_t Core_Input_PollAllDevices = 0x0053f5b0;

    // Polls initial background tasks under lock until ready before entering main loop.
    inline constexpr uintptr_t Core_GameFramework_InitRun = 0x005415d4;

    // Traverses Top-Right 3D draw root (param_1 + 0x390)
    inline constexpr uintptr_t Core_MethodTreeMgr_CallRootDrawTopRight = 0x00543804;

    // Locks node mutex (+0x3c), invokes callback (+0x2c) if not paused (+0x44 & 1), recurses children
    inline constexpr uintptr_t Core_MethodTreeNode_Call = 0x0054380c;

    // Recursive MethodTreeNode child traversal without mutex lock
    inline constexpr uintptr_t Core_MethodTreeNode_CallRecursive = 0x00543884;

    // Constructs 4x3 affine transform matrix from Scale, Euler Angles (BAM), and Translation vectors
    inline constexpr uintptr_t Math_Matrix4x3_MakeSRT = 0x005442b8;

    // Scales the 3 basis column vectors of a 4x3 affine matrix by (sx, sy, sz) without affecting translation.
    inline constexpr uintptr_t Math_Matrix4x3_Scale = 0x005443e8;

    // Invokes vtable +0x58 (InitRun) and tail-calls vtable +0x60 (StartMainLoop).
    inline constexpr uintptr_t Core_GameFramework_StartRun = 0x00549464;

    // Per-frame logic update: invokes sead::MethodTreeMgr calc pass (FUN_0054b3d8).
    inline constexpr uintptr_t Core_GameFramework_ProcCalc = 0x005494f0;

    // Calls Core_MethodTreeNode_Call on root calc node (param_1 + 0x20)
    inline constexpr uintptr_t Core_MethodTreeMgr_CallRootCalc = 0x0054b3d8;

    // Calls Core_MethodTreeNode_Call on Bottom draw root (param_1 + 0x250)
    inline constexpr uintptr_t Core_MethodTreeMgr_CallRootDrawBottom = 0x0054b3e0;

    // Calls Core_MethodTreeNode_Call on Top-Left draw root (param_1 + 0x110)
    inline constexpr uintptr_t Core_MethodTreeMgr_CallRootDrawTopLeft = 0x0054b3e8;

    // Single-frame tick: executes ProcCalc (+0x6C), ProcDraw (+0x68), sync/VBlank, SVC 0x28 delta, and command buffer flip.
    inline constexpr uintptr_t Core_GameFramework_ProcFrame = 0x0054c05c;

    // Records initial SVC 0x28 ticks and loops infinitely calling Core_GameFramework_ProcFrame (vtable +0x64).
    inline constexpr uintptr_t Core_GameFramework_StartMainLoop = 0x0054c454;

    // Initializes 128-bit PRNG state from 32-bit seed using Knuth/Mersenne multiplier 0x6c078965.
    inline constexpr uintptr_t Core_Prng_InitXorShift128 = 0x0055bb14;

    // Standard 128-bit Xorshift PRNG generator with shift parameters (11, 8, 19).
    inline constexpr uintptr_t Core_Prng_NextXorShift128 = 0x0055bbb0;

    // Inserts TaskBase into intrusive task list sorted by priority byte (+0x61)
    inline constexpr uintptr_t Core_TaskMgr_InsertTaskSorted = 0x0055daa0;

    // Processes sead::TaskMgr creation queue before frame calc
    inline constexpr uintptr_t Core_TaskMgr_BeforeCalc = 0x0055dbb0;

    // sead::TaskMgr::doCreateTask_: instantiates TaskBase via Core_TaskClassId_Instantiate and attaches to parent tree
    inline constexpr uintptr_t Core_TaskMgr_CreateTaskFromReq = 0x0055dda0;

    // Processes sead::TaskMgr destruction/fadeout queue after frame calc
    inline constexpr uintptr_t Core_TaskMgr_AfterCalc = 0x0055e24c;

    // sead::TaskMgr::changeTaskState_: transitions TaskBase through states 1..7 (Prepare, Running vtbl+0x2C, Destroyable vtbl+0x44/+0x48, Dead vtbl+0x34)
    inline constexpr uintptr_t Core_TaskMgr_ChangeTaskState = 0x0055e370;

    // sead::TreeNode::pushBackChild: detaches node and appends to parent's intrusive child list
    inline constexpr uintptr_t Core_TreeNode_PushBackChild = 0x0055fb64;

    // sead::Framework::run: initializes sead::MethodTreeMgr and enters Core_GameFramework_StartRun.
    inline constexpr uintptr_t Core_SeadFramework_Run = 0x00560c20;

    // Multiplies 4x3 affine transform matrix by 3D rotation matrix around X-axis using Math_CosIdx and Math_SinIdx
    inline constexpr uintptr_t Math_Matrix4x3_RotateX = 0x005664d4;

    // Multiplies 4x3 affine transform matrix by 3D rotation matrix around Y-axis using Math_CosIdx and Math_SinIdx
    inline constexpr uintptr_t Math_Matrix4x3_RotateY = 0x005665d8;

    // Multiplies 4x3 affine transform matrix by 3D rotation matrix around Z-axis using Math_CosIdx and Math_SinIdx
    inline constexpr uintptr_t Math_Matrix4x3_RotateZ = 0x00566710;

    // Initializes 4x3 matrix with pure rotation around the Z axis
    inline constexpr uintptr_t Math_Matrix4x3_MakeRotationZ = 0x005667a4;

    // Constructs a 4x3 rotation matrix from Euler angles in ZYX multiplication order: R = Rx * Ry * Rz
    inline constexpr uintptr_t Math_Matrix4x3_MakeRotationZYX = 0x00566814;

    // Constructs a 4x3 rotation matrix from Euler angles in YXZ multiplication order: R = Ry * Rx * Rz
    inline constexpr uintptr_t Math_Matrix4x3_MakeRotationYXZ = 0x005668a4;

    // Performs Gram-Schmidt orthonormalization on the 3 basis column vectors of a 4x3 matrix
    inline constexpr uintptr_t Math_Matrix4x3_Orthonormalize = 0x00566934;

    // Periodically updates the global time singleton object at DAT0056a928 → 0x00AD46B0. This is the function that keeps the i
    inline constexpr uintptr_t Time_PeriodicTimeUpdater = 0x0056a74c;

    // NOT renamed in Ghidra as of 2026-09-07 audit (still FUN_0056aa90) despite done status here. Real decompile calls Time_JulianDaySubFieldCalculator/ConvertTicksToDate/ConvertTicksToWallClock - plausible but unconfirmed RTC link, no direct SVC call visible.
    inline constexpr uintptr_t Time_ConvertHardwareRtcToGameDate = 0x0056aa90;

    // NOT renamed in Ghidra as of 2026-09-07 audit (still FUN_0056abe0) despite done status here. Body not re-verified this pass.
    inline constexpr uintptr_t Time_GetEpochDate2012 = 0x0056abe0;

    // Returns a period index (0-22) representing where the current date falls within the annual season calendar. Used by FUN00
    inline constexpr uintptr_t Time_GetSeasonPeriodIndex = 0x0056ac80;

    // Maps birth month and day to one of 12 astronomical Zodiac signs (0: Capricorn .. 11: Sagittarius) using 12 cutoff date pairs at DAT_0088f142.
    inline constexpr uintptr_t Time_GetZodiacSignFromDate = 0x0056AEE8;

    // This function is the direct source of the 2050 date limit.
    inline constexpr uintptr_t Time_NormalizeYearRange_2050Limit = 0x0056bbd4;

    // FABRICATED description (audited 2026-09-07): NOT renamed in Ghidra (still FUN_0056bfd8). Real decompile has nothing to do with hour/6AM - it validates year>=2012 and month/day fields then calls Core_ErrorAbortHandler on failure. See systems/time-engine.md audit note.
    inline constexpr uintptr_t Time_Check6AmDailyRolloverBoundary = 0x0056bfd8;

    // NOT renamed in Ghidra as of 2026-09-07 audit (still FUN_0056c288) despite done status here. Real decompile plausibly matches (writes offset, clamps [2012,2050] via NormalizeYearRange_2050Limit) but 'title screen settings' origin is inferred, not confirmed from callers.
    inline constexpr uintptr_t Time_SetPlayerTimeTravelOffset = 0x0056c288;

    // NOT renamed in Ghidra as of 2026-09-07 audit (still FUN_0056c344) despite done status here. Body not re-verified this pass.
    inline constexpr uintptr_t Save_ReadClockHeaderRecord = 0x0056c344;

    // Selects daily premium double-price item for Re-Tail and binds STR_Recycle_High to exterior chalkboard
    inline constexpr uintptr_t RecycleShop_InitDailyPremiumItem = 0x0056C548;

    // Initializes the 8 interactive flea market selling tables and prices inside Re-Tail
    inline constexpr uintptr_t RecycleShop_InitFleaMarketStalls = 0x0056C634;

    // Constructs Isabelle PWP celebration ceremony actor with Mayor and 3 villager attendee slots
    inline constexpr uintptr_t AcNpcSpSecretaryCeremony_ctor = 0x00576484;

    // Chebyshev metric candidate tile distance validator for villager wandering pathfinding
    inline constexpr uintptr_t Npc_AcNpc_WanderSearchCandCB_Execute = 0x005781D0;

    // Constructs AcNpc base actor, initializes AI state machine and audio receivers
    inline constexpr uintptr_t Npc_AcNpc_ctor = 0x0057A4F0;

    // Vtable slot +0x08: checks whether actor instance is active and valid in memory.
    inline constexpr uintptr_t Actor_AcObjectBase_IsActive = 0x0057aa98;

    // Initializes StageOpusMgr singleton binds audio dispatch channels and sets initial volume state
    inline constexpr uintptr_t Audio_Bgm_StageOpusMgr_Init = 0x005831A8;

    // Crossfades and switches active stage BGM stream based on target location and stage ID
    inline constexpr uintptr_t Audio_Bgm_SwitchStageBgm = 0x005832F8;

    // Maps game location flags to specific StageOpus BGM classes (Town, Tour, Island, Office, Club LOL)
    inline constexpr uintptr_t Audio_Bgm_ResolveStageId = 0x0058392C;

    // Computes minute 59 countdown frames for smooth crossfade transition into top-of-hour theme
    inline constexpr uintptr_t Audio_Bgm_CalculateCrossfadeFrames = 0x00588BEC;

    // Sets target volume and fade rate on active BGM voice channel
    inline constexpr uintptr_t Audio_Bgm_SetTrackVolumeAndFade = 0x00589F40;

    // Initializes 3D transform of dropped ground item: centers at tile +16.0f, samples ground height, applies 1.0f scale (or table offset for flora/shells), sets shadow flags at +0x74.
    inline constexpr uintptr_t Item_SetupDropActorTransform = 0x0058eaf8;

    // Renders ground item actor: constructs 4x3 model matrix via Math_Matrix4x3, dispatches mesh draw call for FgItemOutside model, and projects shadow blob.
    inline constexpr uintptr_t Item_RenderDropActor = 0x0058f2f0;

    // Loops through all ResMesh entries of a 3D model instance (+0x108), reads meshCount (+0xB4) and relative pointer (+0xB8) from ResModelData, and calls Gfx_ResMesh_DrawMesh (0x0048CF5C) for each submesh.
    inline constexpr uintptr_t Flora_BsFgProc_RenderMultiMesh = 0x0058f6b0;

    // Spawns ground drop actor on tile: handles special items (cracks, holes, present wrapping), reads Item.bin param record, resolves model name via Item_ResolveDropModelName, sets up actor.
    inline constexpr uintptr_t Item_SpawnGroundDropOnTile = 0x0058f778;

    // Processes shovel hit on rock tile: checks rock type via Town_EvaluateRockTypeAndLuck, enqueues drop event into 4-slot queue.
    inline constexpr uintptr_t Town_ProcessShovelHitOnStone = 0x005956c4;

    // Polls 4-slot shovel tile event queue (DAT_009b318a + idx*0x12), handles codes 0x0B/0x0C/0x22, clears finished slot
    inline constexpr uintptr_t Town_PollShovelTileEvent = 0x005968bc;

    // Evaluates stone visual types (0x71..0x7A), cancels coin drop if Bad Money Luck active (DAT_00952f68 == 1), returns rock action type (2 normal, 3 money rock, 4 breakable ore rock).
    inline constexpr uintptr_t Town_EvaluateRockTypeAndLuck = 0x00596d80;

    // Dispatches draw calls and animation updates for visible foreground objects
    inline constexpr uintptr_t Flora_BsFgProc_RenderDispatch = 0x0059a550;

    // Allocates memory heaps for BsFgProc Setup Resource and MyDsnMgr
    inline constexpr uintptr_t Flora_BsFgProc_SetupResources = 0x0059b838;

    // Triggers tree shake animation from left or right with 24.0f impulse and 45.0f height
    inline constexpr uintptr_t Flora_Tree_TriggerShakeAnimation = 0x0059bc3c;

    // Loads FgObjAnim.bcres and initializes outside field object animations
    inline constexpr uintptr_t Flora_BsFgProc_InitFieldObjectAnimations = 0x0059c5ac;

    // Returns 1-byte shovel tile event result code from 4-slot queue at DAT_009b318a + slotIdx * 0x12
    inline constexpr uintptr_t Town_GetShovelEventResultCode = 0x0059dc88;

    // Spawns rewards around struck rock for up to 8 strikes (do..while i<8): routes to 8 adjacent open tiles (0x0085E0C8/0x0085E0E8), drops progressive Bells or gems if Silver Shovel / Ore Luck active.
    inline constexpr uintptr_t Town_SpawnRockHitReward = 0x0059ea7c;

    // Allocates wrapper descriptor and binds MSBT binary buffer pointer
    inline constexpr uintptr_t Msg_MsbtWrapper_Load = 0x005B07B8;

    // Initializes 8-byte FlowNodeWrapper stack struct with vtable 0x00906eb4 and node pointer
    inline constexpr uintptr_t Script_FlowNodeWrapperInit = 0x005b0838;

    // Allocates wrapper descriptor and binds MSBF binary buffer pointer
    inline constexpr uintptr_t Msg_MsbfWrapper_Load = 0x005B0854;

    // Releases MSBF wrapper descriptor and clears buffer references
    inline constexpr uintptr_t Msg_MsbfWrapper_Destroy = 0x005B0870;

    // Zeroes out internal wrapper buffer and state fields
    inline constexpr uintptr_t Msg_MsbfWrapper_Clear = 0x005B0898;

    // Converts a raw state index (from FUN002F755C) into a weather type integer used by the record index formula in FUN001E63D
    inline constexpr uintptr_t Weather_MapStateIndexToWeatherType = 0x005b2fe0;

    // Checks bit 1 of state flag table DAT_00887F00 for the given state index (< 0xA5) to enable player-relative culling.
    inline constexpr uintptr_t Core_CheckStateHasPlayerRelativeCulling = 0x005b3cec;

    // Cycles 16-slot pocket inventory backward (& 0xF) to previous equippable tool (D-Pad Left/Right), swaps with hand slot
    inline constexpr uintptr_t Player_Inventory_CycleToolBackward = 0x005bf384;

    // Cycles 16-slot pocket inventory forward (& 0xF) to next equippable tool (D-Pad Right/Left), swaps with hand slot
    inline constexpr uintptr_t Player_Inventory_CycleToolForward = 0x005bf6ec;

    // Requests local player actor (Player_GetPlayerActorPointer(4,0)) to equip or unequip hand item via 0x0065FD5C
    inline constexpr uintptr_t Player_RequestEquipHandItem = 0x005c0bc4;

    // Returns pointer to player 3D position vector (+0x14) for given player index 0..3.
    inline constexpr uintptr_t Player_GetPlayerPosition = 0x005c1d38;

    // Retrieves 38-byte identity buffer for player slot index 0..3 from global table DAT_00AAC9A4.
    inline constexpr uintptr_t Player_GetPlayerIdentityBuffer = 0x005c2364;

    // Retrieves active AcPlayer* actor pointer from table DAT_00AAC994 for given player index 0..3.
    inline constexpr uintptr_t Player_GetPlayerActorPointer = 0x005c2428;

    // Isabelle sends town tree anniversary commemorative mail Mail_SP_Secretary with sapling clock item 0x3042 attached.
    inline constexpr uintptr_t Town_SendIsabelleAnniversaryReward = 0x005c507c;

    // Increments a 64-bit counter (DAT005c96dc as {uint32 lo; uint32 hi;}) by 1, with special-case logic to skip the value 0 o
    inline constexpr uintptr_t Core_IncrementNonZero64BitCounter = 0x005c96a0;

    // c void FUN005c9760(void) { puVar1 = DAT005c97b4; // struct ptr if (DAT005c97b4[1] == 0) { // lazy-init check: not yet lo
    inline constexpr uintptr_t Save_LoadLazySaveResource = 0x005c9760;

    // Iterates over all 10 villager slots in the save buffer. For each slot, reads a uint16 field at offset +0x2c and writes i
    inline constexpr uintptr_t Town_ReadVillagerSlots = 0x005c9a24;

    // Trivial getter. Returns the current runtime pointer to the gardenplus.dat in-memory buffer.
    inline constexpr uintptr_t Save_GetGardenPlusBufferPointer = 0x005c9d64;

    // Allocates the runtime save buffer, constructs C++ objects in-place, then initializes their fields. Paired with FUN0012cc
    inline constexpr uintptr_t Save_AllocateAndConstructSaveBuffer = 0x005c9dd4;

    // Resets TownAcres, playable grids, villager array, and player slots to default values. [audit 2026-09-07: one call was misattributed, list was non-exhaustive — see functions/005CA2C4_*.md]
    inline constexpr uintptr_t Town_ResetSaveBuffer_AllSubObjects = 0x005ca2c4;

    // The primary C++ object constructor for the gardenplus.dat buffer. Called from FUN005c9dd4 with param1 = buffer + 0x80. C
    inline constexpr uintptr_t Save_SaveObjectMasterConstructor = 0x005ca4f4;

    // Creates special system letter from template (e.g. Mail_SP_Postoffice) with recipient, stationery, item attachment, and queue flags.
    inline constexpr uintptr_t Mail_CreateSpecialLetter = 0x005CB34C;

    // Initialises the C++ object region immediately after the 167,936-byte raw data block in the save buffer. Called from FUN0
    inline constexpr uintptr_t Save_SaveBufferSubRegionConstructor = 0x005ccdc8;

    // Looks up 8-byte surface material descriptor in DAT_0095b730 for given collision byte ID.
    inline constexpr uintptr_t Town_GetTileCollisionMaterialInfo = 0x005cd040;

    // Checks DAT_0095c91e attribute table: returns 0 for walkable, 1 for barrier/cliff, 2 for water, 3 for water edge.
    inline constexpr uintptr_t Town_CheckCollisionAttributeBlocked = 0x005cd194;

    // Resolves hardware region (Japan=0 USA=1 Europe=2) and language to return game language index (0..9) for MSBT localization
    inline constexpr uintptr_t System_GetLanguageIndex = 0x005D3734;

    // Dispatches flowchart state machine execution: fetches active node and calls virtual handler based on node type
    inline constexpr uintptr_t Script_MsbfExecuteCurrentNode = 0x005d4488;

    // Unpacks Type 1 message node binds dialogue string and opens villager text box with emotion animation
    inline constexpr uintptr_t FlowSeq_ExecuteMessageNode = 0x005F2614;

    // Advances sequential MSBF flowchart node index or flags flow sequence completion
    inline constexpr uintptr_t FlowSeq_StepToNextNode = 0x005F29A4;

    // Evaluates boolean condition in MSBF branch node and transitions to appropriate destination node
    inline constexpr uintptr_t FlowSeq_StepBranchNode = 0x005F2A4C;

    // Evaluates multi-way choice table in MSBF flow resolving player dialogue choice index to target node
    inline constexpr uintptr_t FlowSeq_StepMultiBranchNode = 0x005F2AFC;

    // Executes Type 2 action node in MSBF flowchart invoking receiver hook and advancing next node
    inline constexpr uintptr_t FlowSeq_ExecuteActionNode = 0x005F305C;

    // Resets active dialogue state machine clears string buffers and closes speech window
    inline constexpr uintptr_t TalkEngine_ResetDialogueBuffer = 0x00600EE4;

    // Loads localized UMSBT file for active villager personality selects language stream and binds to talk state
    inline constexpr uintptr_t TalkEngine_LoadActiveDialogue = 0x00601664;

    // Resolves 16-bit Acre ID to RomFS model name string from master table at VA 0x0094D4C4 (total 361 entries, limit 0x169).
    inline constexpr uintptr_t Town_GetAcreModelNameById = 0x00604628;

    // Checks whether given acre ID belongs to outdoor town terrain (id < 0x109, 265 acres).
    inline constexpr uintptr_t Town_IsOutdoorAcreId = 0x00604638;

    // Checks whether given acre ID belongs to indoor room spaces (id - 0x109 < 0x60, 96 rooms).
    inline constexpr uintptr_t Town_IsIndoorAcreId = 0x00604648;

    // Returns the 8-bit Acre Category code from DAT_0094da68 for a given 16-bit Acre ID.
    inline constexpr uintptr_t Town_GetAcreCategoryCodeById = 0x00604660;

    // Validates mounted savefile size strictly equals 0x89B00 (563968 bytes = garden_plus.dat) and archive status is ready
    inline constexpr uintptr_t Save_PreCheckSaveBuffer = 0x006064BC;

    // Performs rendering or UI operations using a sub-object at param1 + 0x18. Calls FUN00300fdc but discards the return value
    inline constexpr uintptr_t Core_UiRenderingFunction = 0x006079b8;

    // Retrieves pointer to global cylinder curvature parameter block DAT_009AA614 (cylinder radius R, inverse scale, camera distance).
    inline constexpr uintptr_t World_GetCylinderCurvatureParameters = 0x0060b60c;

    // Vector adds the 4 16-bit corner heights of two 10-byte tile structures.
    inline constexpr uintptr_t Town_AddTileCornerHeights = 0x0060c118;

    // Copies 10-byte tile structure (4 corner ushorts, byte 8 collision type, byte 9 elevation/flags).
    inline constexpr uintptr_t Town_CopyTileStruct10B = 0x0060c254;

    // Sets uint16 acre ID to 0x109. Called for all 42 entries in the 7x6 TownAcres grid.
    inline constexpr uintptr_t Town_SetDefaultAcreId_109 = 0x00611d34;

    // Constructs FieldTownGrid: 42 master acre IDs (84B), 20 playable acre tile grids (20,480B), and 20 grass wear grids (5,120B).
    inline constexpr uintptr_t Town_ConstructFieldTownGrid = 0x006127ac;

    // SOLVED TOWN ACRES RUNTIME HANDLER. Initializes 7x6 TownAcres (0x53484) and 5x4 playable acres.
    inline constexpr uintptr_t Town_InitTownGridAndAcres = 0x00612820;

    // Deposits funds into ABD savings account clamped to limit (hardcoded 999,999,999 in game callers); validates 0xBA checksum at +7 and decrypts via ROL32
    inline constexpr uintptr_t Player_Abd_DepositClamped = 0x00612CD4;

    // Withdraws funds from ABD savings account clamped to 0; validates checksum and decrypts balance before subtraction
    inline constexpr uintptr_t Player_Abd_WithdrawClamped = 0x00612D80;

    // Returns a pointer to the global weather data source object. The object contains weather pattern records of size 0x8C (14
    inline constexpr uintptr_t Weather_GetWeatherPatternData = 0x0061494c;

    // Not a thunk (audited 2026-09-07) - full duplicate of the 52x24 weather-type table lookup in FUN0062E094 but using current time singleton instead of explicit date param
    inline constexpr uintptr_t Weather_Thunk_ResolveWeatherType = 0x0062e084;

    // Resolves weather type byte from a 52x24 lookup table indexed by period index (0-51) and normalised hour (0-23). Called t
    inline constexpr uintptr_t Weather_ResolveWeatherType_52x24 = 0x0062e094;

    // Returns base precipitation particle density float from 7-entry LUT for weather type (0-6).
    inline constexpr uintptr_t Weather_GetPrecipitationRateForType = 0x0062ebc4;

    // Returns base wind speed float from 7-entry LUT for weather type (0-6).
    inline constexpr uintptr_t Weather_GetWindSpeedForType = 0x0062ebe0;

    // Computes the current weather period index from a date object and stores it in the singleton DAT002FB358. Always terminat
    inline constexpr uintptr_t Weather_ResolvePeriodIndexFromDate = 0x0062eee8;

    // Given a date object (param1), resolves and returns a period index used by the weather table lookup system (FUN0062E094).
    inline constexpr uintptr_t Weather_ResolveWeatherPeriodIndex = 0x0062ef1c;

    // Resolves weather row for Tortimer Island using 3-day cyclic table [4, 21, 33] indexed by JulianDay % 3.
    inline constexpr uintptr_t Weather_ResolveIslandWeatherWeekIndex = 0x0062efd4;

    // Checks if current weather is clear and time is between 19:00 and 04:00 for shooting stars
    inline constexpr uintptr_t Weather_CheckMeteorShowerActiveHours = 0x0062F4F4;

    // Calculates monthly interest on ABD savings (0.5%, max 99,999 Bells), deposits interest to +0x6B8C, sends Mail_SP_Postoffice letter, and awards 8 tiers of savings milestone items (100k to 100M Bells).
    inline constexpr uintptr_t PostOffice_UpdateMonthlyInterestAndSavingsRewards = 0x0062F7D0;

    // Constructs AcNpcNml animal villager actor, binds vtable 0x008F7304 and initializes animation components
    inline constexpr uintptr_t Npc_AcNpcNml_ctor = 0x0064B410;

    // Caches previous frame 3D coordinates and facing rotation for interpolation and movement delta calculations
    inline constexpr uintptr_t Player_UpdatePreviousCoords = 0x0064BC6C;

    // Tests equipped tool target flags against interaction candidate resolving shovel dig fish water or bug net catch action
    inline constexpr uintptr_t Player_ResolveToolActionTarget = 0x0064BE70;

    // Dispatches Player FSM state transitions across 235 states (0xEB). Invokes on_exit handler (&DAT_00842644 + oldState * 0x1C), updates param_1 + 0x1A9, invokes on_enter handler (&DAT_00842634 + newState * 0x1C), and triggers post-transition hooks.
    inline constexpr uintptr_t Player_Fsm_TransitionState = 0x0064c100;

    // Returns pointer to 4-byte tile item slot at (tileX, tileY, layer) via 0x006A4E7C + 0x002FEB90
    inline constexpr uintptr_t Town_GetTileItemPtr = 0x0064f188;

    // Computes player world transform matrix and enqueues matrix to the active scene draw list
    inline constexpr uintptr_t Player_BuildWorldMatrix = 0x0064F26C;

    // Evaluates player stumbling/tripping during running (TUMB debug tag). Checks for King Tut Mask (0x28B8) or Bad Physical Luck (DAT_00952f68 == 9). T = 450 + RNG(0..299) frames (15.0 to 25.0s). When T==1, calls Player_ExecuteTumbleTransition.
    inline constexpr uintptr_t Player_CheckAndTriggerTumble = 0x00653EB0;

    // Evaluates locomotion state machine transitioning between walk run net sneak swim and dive states
    inline constexpr uintptr_t Player_UpdateStateMachine = 0x006540B8;

    // FSM State 0x9F (Tumble / Trip) Update Handler: Keyframe 9.0 plays impact dust/sound 0x1000542. At 11.0 balloon detaches into sky. At 6.0 takeout drink spills into puddle actor 0x207. On animation end, transitions to stand-up recovery anim (0xE9..0xEC).
    inline constexpr uintptr_t Player_State_Tumble_OnUpdate = 0x0065546c;

    // FSM State 0x9F (Tumble / Trip) Exit Handler: Cleans up spilled puddle actors at +0x1348, resets tumble flags and motion state.
    inline constexpr uintptr_t Player_State_Tumble_OnExit = 0x00657e50;

    // FSM State 0x9F (Tumble / Trip) Enter Handler: Plays anim 0xE6 (bare), 0xE7 (rod/net/umbrella), or 0xE8 (bag). Invalids/drops Takeout Drink (0x10) or Balloon (0x0E) from hand.
    inline constexpr uintptr_t Player_State_Tumble_OnEnter = 0x0065f5cc;

    // Player FSM State 0x49 OnUpdate: resolves target tile ahead, checks terrain/item/hit flags, transitions to 0x4A/0x4B/0x4C/0x4D
    inline constexpr uintptr_t Player_State_ShovelSwing_OnUpdate = 0x006628e0;

    // Validates terrain height and collision obstacles ahead at 24.0f distance before executing trip. If unobstructed, triggers locomotion action 0x9F (flat fall tumble).
    inline constexpr uintptr_t Player_ExecuteTumbleTransition = 0x00663F08;

    // Player FSM State 0x4F OnEnter: plays dig/bury animation 0x49/0x4C and targets tile +0x8CA/+0x8CB
    inline constexpr uintptr_t Player_State_ShovelDigHole_OnEnter = 0x00668c58;

    // Master tool-use dispatcher switching on Item_GetEquipSubtype: 2=Axe(0x55), 5=Shovel(0x49), 6=Can(0x6C), 10=Slingshot(0xA0), etc.
    inline constexpr uintptr_t Player_DispatchToolUseAction = 0x00669710;

    // Player FSM State 0x52 OnEnter: plays fill/hit animation 0x4F or 0x47 depending on +0x8CC
    inline constexpr uintptr_t Player_State_ShovelFillOrHit_OnEnter = 0x0066e64c;

    // Player FSM State 0x49 OnEnter: starts shovel swing animation 0x47, initializes target tile (+0xBDC/+0xBDD) and undecided outcome (0xEB)
    inline constexpr uintptr_t Player_State_ShovelSwing_OnEnter = 0x006720c8;

    // Player FSM State 0x4A OnUpdate: polls shovel tile event and dispatches result codes 0x10..0x1C to FSM 0x4C, 0x4F, 0x52, or 0x0067747C
    inline constexpr uintptr_t Player_State_ShovelDig_OnUpdate = 0x00674588;

    // Allocates FSM payload and transitions player to FSM 0x50 (shovel pickup/show item) with item and mode
    inline constexpr uintptr_t Player_TransitionToShovelPickupState = 0x0067747c;

    // Player FSM State 0x4A OnEnter: plays dig animation 0x48, submits shovel tile event (mode 2) via 0x005956C4, stores result code at +0x8CC
    inline constexpr uintptr_t Player_State_ShovelDig_OnEnter = 0x00680934;

    // Triggers star wish attempt when player presses A without tools looking at sky
    inline constexpr uintptr_t Player_PerformStarWish = 0x00680E00;

    // Verifies equipped tool subtype matches expected param_3 and transitions Player FSM to state param_2
    inline constexpr uintptr_t Player_TryToolFsmTransition = 0x006812e4;

    // Player FSM State 0x50 OnEnter: plays shovel item pickup animation 0x4D and faces dug tile
    inline constexpr uintptr_t Player_State_ShovelPickup_OnEnter = 0x00681d5c;

    // Handles D-Pad tool switching (player +0x91A bits 1/2/3): cycles tools forward/backward or unequips tool on D-Pad Down
    inline constexpr uintptr_t Player_Input_HandleDPadToolSwitch = 0x00682568;

    // Dispatches shovel strike on stone: checks distance <= 32.0f, invokes Town_ProcessShovelHitOnStone, triggers bounce-back recoil.
    inline constexpr uintptr_t Player_HitStoneWithShovel = 0x006828bc;

    // Renders player character model, applies texture swaps for facial expressions, and projects dynamic circular shadow with radius scaled by 13.0f.
    inline constexpr uintptr_t Player_AcPlayer_Draw = 0x0068b9bc;

    // Snaps player vertical elevation to town heightmap resolves collision against obstacles and updates physics
    inline constexpr uintptr_t Player_UpdateMovementPhysics = 0x0068C0EC;

    // Rotates velocity vector by player facing angle and applies 3D displacement to position
    inline constexpr uintptr_t Player_ApplyVelocityAndRotation = 0x0068C1FC;

    // Generates 4x3 LookAt camera matrix from Eye (+0x30) and Target (+0x24) with pitch/yaw rotations and cylinder curvature projection.
    inline constexpr uintptr_t Player_Camera_CalculateLookAtMatrix = 0x0068dd20;

    // Updates primary 3D top-screen viewport (+0x14) and secondary bottom-screen viewport (+0xDC), syncing CameraGame singleton DAT_0094F870.
    inline constexpr uintptr_t Player_Camera_UpdateDualViewports = 0x0068e710;

    // Destructor / cleanup handler for g3d::ResourceLink. Restores DAT_0090171c, releases split resource buffers.
    inline constexpr uintptr_t Gfx_g3d_ResourceLink_Dtor = 0x00690800;

    // Manager tick iterating over town's 10 villager slots: updates wander pathfinding, home/outdoor presence, and interaction state.
    inline constexpr uintptr_t Npc_BsNpcMgr_UpdateVillagers = 0x006a0c58;

    // Constructs central BsNpcMgr manager (max 10 villagers, up to 14 on Main Street, 4x4 acre boundary clamping)
    inline constexpr uintptr_t Npc_BsNpcMgr_ctor = 0x006A0D60;

    // Dispatches .cro dynamic modules based on current game state flags. Called during scene transitions. Reads state via FUN0
    inline constexpr uintptr_t Core_DispatchCroModule = 0x006a3578;

    // Initializes the active field/world map for current state transition, invoking Town_FieldFactory_CreateBuilderForState and setting active field pointers.
    inline constexpr uintptr_t Town_InitializeCurrentStateField = 0x006a506c;

    // Converts world coordinates (X, Z) into acre indices (stride 512) and tile coordinates (stride 32, 0..15).
    inline constexpr uintptr_t Town_WorldPosToAcreAndTileCoords = 0x006a5a34;

    // Converts integer tile coordinates (tileX, tileY) to continuous world coordinates: X = tileX * 32.0f + 16.0f, Z = tileY * 32.0f + 16.0f, Y = getGroundElevation.
    inline constexpr uintptr_t Town_TileCoordToWorldPos = 0x006a5e04;

    // Selects sub-triangle within 32x32 tile quad by evaluating diagonal lines dx+dz and dz-dx.
    inline constexpr uintptr_t Town_GetTileTriangleVertices = 0x006a8354;

    // Converts museum category and relative index to global 16-bit ACNL item ID
    inline constexpr uintptr_t Item_GetItemIdFromCategoryIndex = 0x006BAD9C;

    // Clears 1372-byte museum save block at +0x6AE38: sets 274 dates to 2012-01-01 and zeroes 274 flags
    inline constexpr uintptr_t Museum_InitDonationsSaveBlock = 0x006BB3FC;

    // Marks specimen as donated with special town flag (5) and sets current in-game date
    inline constexpr uintptr_t Museum_ForceDonateTownSpecimen = 0x006BB544;

    // Records donation by active player (1..4), writes packed date, checks wing completion, and updates catalog
    inline constexpr uintptr_t Museum_DonateSpecimen = 0x006BB660;

    // Initializes 16 pocket slots, zeroes stack flags, and resets pocket wallet Bells balance to 0.
    inline constexpr uintptr_t Save_Player_InitSlotRecord = 0x006bc958;

    // Queries terrain tile collision type against soil bitmask DAT_0095cd1a to test if trees/flowers can grow.
    inline constexpr uintptr_t Town_CheckTileAllowsFloraGrowth = 0x006c478c;

    // Resolves tile collision type byte from acre grid and returns normalized collision ID.
    inline constexpr uintptr_t Town_GetTileCollisionType = 0x006c4b20;

    // Computes terrain ground height at world position (X, Z) using grd_jmp tile quad triangle planes and ramp interpolation.
    inline constexpr uintptr_t Town_GetGroundHeightAtWorldPos = 0x006c5320;

    // Checks if tile at world position is blocked by water, cliffs, or collision barriers via DAT_0095c91e.
    inline constexpr uintptr_t Town_CheckTileCollisionBlocked = 0x006c5528;

    // Binds acre materials and activates river/ocean UV texture animation at 2.0f speed
    inline constexpr uintptr_t Town_AcreModel_InitMaterialsAndUvAnimation = 0x006cf1f0;

    // Simple one-liner getter. [audit 2026-09-07: prior doc's pointer-offset pattern and caller layout claims did not match live decompile — see functions/006D0EAC_*.md]
    inline constexpr uintptr_t Core_GetStateTransitionContext = 0x006d0eac;

    // Reads fields from a large object at param1 (offsets 0x2768-0x27c6) and interacts with network-layer functions. Calls FUN
    inline constexpr uintptr_t Core_NetworkSessionObjectHandler = 0x006e1d70;

    // Initializes AcPlayer actor instance transform model data and locomotion state machine
    inline constexpr uintptr_t Player_Init = 0x006E3724;

    // Resolves animation record and relocates skeletal animation resource
    inline constexpr uintptr_t HumanAnim_RelocateAnimationResource = 0x006e3ca0;

    // Unloads all active animation banks and flushes pending resources
    inline constexpr uintptr_t HumanAnim_UnloadAllAnimationBanks = 0x006e3cc4;

    // Initializes HumanAnimManager singleton and loads AnimParam.bin across 14 banks
    inline constexpr uintptr_t HumanAnim_InitManagerAndLoadParamBin = 0x006e3df4;

    // Unbinds 16-byte animation records for an animation bank
    inline constexpr uintptr_t HumanAnim_UnbindBankAnimations = 0x006e4120;

    // Binds skeletal animation tracks and facial blend tracks from CGFX DICT
    inline constexpr uintptr_t HumanAnim_BindBankAnimations = 0x006e4228;

    // Loads humanAnim%s.bcres container with 0x80 alignment into bank slot
    inline constexpr uintptr_t HumanAnim_LoadBankBcres = 0x006e4558;

    // Retrieves 18-byte animation parameter from AnimParam.bin table
    inline constexpr uintptr_t HumanAnim_GetParamRecordByIndex = 0x006e4748;

    // Builds shadow projection matrix, applies sun angle shear, and enqueues circle/ellipse shadow into global shadow render queue DAT_00AC0854.
    inline constexpr uintptr_t Gfx_Shadow_SubmitCircleShadow = 0x006ee3cc;

    // Constructs 4x3 world transformation matrix for shadow ellipse from position, orientation angle, and radii.
    inline constexpr uintptr_t Gfx_Shadow_BuildTransformMatrix = 0x006ee508;

    // Initializes 16x16 tile grid (0x400 bytes) for a playable acre. Stride row*0x40 + col*4 (4B/tile)
    inline constexpr uintptr_t Town_InitPlayableAcreTileGrid = 0x006eed70;

    // Finds first unoccupied town resident slot (0..9) and migrates newcomer data from queue (field-level semantics of migrated bytes unconfirmed
    inline constexpr uintptr_t Villager_MoveIn_AssignPlayerSlot = 0x006F3F78;

    // Initialises the array of 10+1 sub-structs within a player's save region. Called once per player in FUN005c9dd4's 4-playe
    inline constexpr uintptr_t Save_PlayerRegionSubObjectInitializer = 0x006f4234;

    // Calculates height Y at query point (X, Z) on 3D triangle plane using cross-product normal and plane equation.
    inline constexpr uintptr_t Town_CalculateTrianglePlaneHeight = 0x006f5840;

    // Returns a state-specific sub-object if bit 0x4000 is set for the given state index. Used in FUN005B2FE0 to handle weathe
    inline constexpr uintptr_t Core_GetStateSubObjectFlag4000 = 0x006f7c54;

    // Iterates town acres, checks Acre ID < 0x169 (361 models), queries Town_GetAcreModelNameById, and builds 128x128 composite traversability grid.
    inline constexpr uintptr_t Town_AcreGrid_BuildCompositeCollisionMap = 0x006f7f48;

    // [audit 2026-09-07: prior /garden.dat string-source claim did not match live decompile — see functions/0070D894_*.md]
    inline constexpr uintptr_t Town_UiStringBuilderForSaveFileLabels = 0x0070d894;

    // Vtable slot +0x68: returns 3D model and skeletal animation asset pointer for given species ID from master table DAT_00869160.
    inline constexpr uintptr_t Actor_AcObjectBase_GetModelAnimationData = 0x00710a1c;

    // Vtable slot +0x84: default base implementation returns float 0.0f shadow Y-offset.
    inline constexpr uintptr_t Actor_AcObjectBase_GetShadowYOffset = 0x00710c00;

    // Validates Section 1 (0x6B84 bytes) profile and appearance CRC32 checksum.
    inline constexpr uintptr_t Save_Player_ValidateProfileCrc32 = 0x00711bec;

    // Calculates player outstanding house mortgage by summing built room tiers across 6 rooms (0x302 byte save records), adding 158k for Welcome amiibo Secret Storeroom (+0x5727), subtracting 10k down payment and repayments.
    inline constexpr uintptr_t Town_CalculatePlayerRemainingDebt = 0x00715550;

    // Calculates house progression stage (0=tent, 1=initial 4x4, 2=6x6, 3=8x8, 4=2F added, 5..9=additional rooms count).
    inline constexpr uintptr_t Town_GetHouseProgressionStage = 0x007155e8;

    // Validates Section 1 (0x6B84B) and Section 2 (0x38F4B) CRC32 checksums across all 4 player slots.
    inline constexpr uintptr_t Save_Player_ValidateAllPlayerChecksums = 0x00719328;

    // Calls FUN00300fdc (result unused) then immediately calls the non-returning FUN002faec0. This is an error/abort path, not
    inline constexpr uintptr_t Save_SaveBufferErrorAbort = 0x0071ee44;

    // Checks if house room has a pending construction/upgrade order (byte at +0x1F != 0)
    inline constexpr uintptr_t Town_HouseIsRoomExpansionPending = 0x0071F360;

    // Checks if a house room is built and active (status byte at +0x1E != 1 and != 5).
    inline constexpr uintptr_t Town_HouseIsRoomActive = 0x0071f3d4;

    // Reads a single byte from a struct array: field +0x36 of element param2. Used to check "level" values for state sub-objec
    inline constexpr uintptr_t Core_ReadStructArrayLevelField = 0x0071f3ec;

    // Packs 4 RGBA floats [0.0..1.0] into 32-bit packed RGBA8 uint32 for PICA200 TexEnv registers
    inline constexpr uintptr_t Gfx_PackRgbaFloatToU32 = 0x0073592C;

    // Tests 3D bounding sphere against 6 camera viewing frustum planes (near, far, left, right, top, bottom).
    inline constexpr uintptr_t Camera_CheckFrustumIntersection = 0x00743cfc;

    // sead::TaskClassID::create: instantiates task via factory callback (type 1/3) or direct ctor ptr (type 2)
    inline constexpr uintptr_t Core_TaskClassId_Instantiate = 0x00748bcc;

    // Tests 1-bit tile occupancy in 16x16 short bitmap: (*(ushort*)(ptr + (layer&1)*32 + (y&15)*2) >> (x&15)) & 1
    inline constexpr uintptr_t Town_HouseTestTileBitmapBit = 0x00751be8;

    // Unpacks two 16-bit parameter words from FLW3 node descriptor at offset +4
    inline constexpr uintptr_t Script_MsbfGetNodeParams16 = 0x00754a80;

    // Returns FLW3 node type byte: 1=Message, 2=Action/Event, 3=Branch/Choice, 4=EntryPoint, 5=Subflow
    inline constexpr uintptr_t Script_MsbfGetNodeType = 0x00754a98;

    // Returns FLW3 node subtype byte (flag / branch count)
    inline constexpr uintptr_t Script_MsbfGetNodeSubType = 0x00754aa4;

    // Returns 32-bit parameter payload from FLW3 node descriptor at offset +4
    inline constexpr uintptr_t Script_MsbfGetNodeParam = 0x00754abc;

    // Calls CalculateSubObjectChecksums across all save regions, then updates small map state.
    inline constexpr uintptr_t Save_SerializeSaveBuffer_CalculateChecksums = 0x00756c34;

    // Calls ValidateSubObjectChecksums to verify CRC32 of all save sub-objects on load.
    inline constexpr uintptr_t Save_DeserializeSaveBuffer_ValidateChecksums = 0x00756c54;

    // Calculates CRC32 over 0x1E4D8 bytes of Field/Town data and writes it to buffer + 0x53424.
    inline constexpr uintptr_t Town_CalculateSubObjectChecksums = 0x00756f20;

    // Verifies that stored CRC32 at buffer + 0x53424 matches recalculated CRC32 over 0x1E4D8 bytes.
    inline constexpr uintptr_t Save_ValidateSubObjectChecksums = 0x00756f90;

    // Checks if relationship state bits [2:0] equal 3 (Best Friend tier, picture reward eligible)
    inline constexpr uintptr_t Villager_CheckIsBestFriend = 0x007570D0;

    // Checks bit 5 of relationship state byte to enforce once-per-day friendship conversation reward
    inline constexpr uintptr_t Villager_CheckSpokenToday = 0x00757108;

    // Checks if relationship state bits [2:0] equal 0 (unassigned / empty resident slot)
    inline constexpr uintptr_t Villager_CheckSlotEmpty = 0x0075711C;

    // Extracts item/gift exchange tier (bits [4:3]) from player-villager relation byte +0x270.
    inline constexpr uintptr_t Villager_GetGiftExchangeTier = 0x00757130;

    // Compares player TownID (+0x621B8), gender (+0x621CC), and UTF-16 town name against villager origin town to determine if player is hometown resident vs visitor.
    inline constexpr uintptr_t Villager_ComparePlayerIdentityWithResident = 0x00757140;

    // Transforms planar (X, Y, Z) coordinates onto cylindrical rolling horizon: X'=X, Y'=(Y+R)*cos(theta), Z'=(Y+R)*sin(theta) with camera distance correction.
    inline constexpr uintptr_t World_CalculateCylinderCurvatureProjection = 0x0075c190;

    // Origin-relative cylinder curvature transform: evaluates binary angle theta from Z*scale*182.04445 and sets Y'=(Y+R)*cos(theta), Z'=(Y+R)*sin(theta).
    inline constexpr uintptr_t World_CalculateCylinderCurvatureProjection_Origin = 0x0075c310;

    // Returns byte 8 of 10-byte tile structure representing surface collision type.
    inline constexpr uintptr_t Town_GetTileRawCollisionByte = 0x0075c620;

    // Unpacks 3 5-bit height values for center, (+16,-16) and (-16,-16) from ushort 0.
    inline constexpr uintptr_t Town_UnpackNorthTriangle = 0x0075c648;

    // Unpacks 3 5-bit height values for center, (-16,+16) and (+16,+16) from ushort 2.
    inline constexpr uintptr_t Town_UnpackSouthTriangle = 0x0075c6bc;

    // Unpacks 3 5-bit height values for center, (-16,-16) and (-16,+16) from ushort 1.
    inline constexpr uintptr_t Town_UnpackWestTriangle = 0x0075c730;

    // Unpacks 3 5-bit height values for center, (+16,+16) and (+16,-16) from ushort 3.
    inline constexpr uintptr_t Town_UnpackEastTriangle = 0x0075c7a0;

    // Extracts elevation level tier (bits 0..1 of byte 9 in tile: 0=beach, 1=lower town, 2=upper town, 3=cliff).
    inline constexpr uintptr_t Town_GetTileElevationLevel = 0x0075c834;

    // Extracts corner 0 height ((ushort0 & 0x1F) << 3) from 10-byte tile structure.
    inline constexpr uintptr_t Town_GetTileCorner0Height = 0x0075c840;

    // Extracts corner 2 height ((ushort2 & 0x1F) << 3) from 10-byte tile structure.
    inline constexpr uintptr_t Town_GetTileCorner2Height = 0x0075c850;

    // Extracts corner 1 height ((ushort1 & 0x1F) << 3) from 10-byte tile structure.
    inline constexpr uintptr_t Town_GetTileCorner1Height = 0x0075c860;

    // Extracts corner 3 height ((ushort3 & 0x1F) << 3) from 10-byte tile structure.
    inline constexpr uintptr_t Town_GetTileCorner3Height = 0x0075c870;

    // Checks flat tile flag (bit 6 of byte 9 in 10-byte tile structure); when true, all 4 corners have identical height.
    inline constexpr uintptr_t Town_IsTileFlat = 0x0075c8a0;

    // Reads active player index (+0x13268) from save/world manager struct (+0x13200).
    inline constexpr uintptr_t Save_GetActivePlayerIndexFromManager = 0x0075d000;

    // Resolves forward tile (X,Z) and ground height ahead of player (32.0f or 64.0f; 1.5x fallback)
    inline constexpr uintptr_t Player_ResolveForwardTilePos = 0x00761798;

    // Checks equipped tool for Silver Shovel (0x335B): sets bit flag param_2[1] |= 1 on rock object to enable multi-gem mineral drop.
    inline constexpr uintptr_t Item_ApplySilverShovelRockModifier = 0x00766a5c;

    // Sets bits [4:3] of relationship state byte during item/present trades and records item ID
    inline constexpr uintptr_t Villager_SetGiftExchangeStatus = 0x00767150;

    // Reads multi-part dinosaur skeleton group ID from item metadata offset +0x12
    inline constexpr uintptr_t Item_GetFossilDinosaurGroupId = 0x00767B44;

    // Extracts 0-based item index from 16-bit Item ID by masking bit 15 (*param_1 & ~0x8000) and subtracting base offset 0x2000, validating range < 0x172B (5931 items). Returns -1 on invalid item ID.
    inline constexpr uintptr_t Item_GetIndexFromItemId = 0x00767db8;

    // Maps specimen category and index to specific 3D exhibit room scene ID (0x4A..0x54)
    inline constexpr uintptr_t Item_GetMuseumExhibitRoomId = 0x0076AC9C;

    // Returns boolean indicating if specimen has been donated (donation flag != 0)
    inline constexpr uintptr_t Museum_IsSpecimenDonated = 0x0076B820;

    // Returns true if aquarium is complete (all 72 fish + all 30 deep-sea diving creatures = 102)
    inline constexpr uintptr_t Museum_CheckAquariumComplete = 0x0076B8D0;

    // Resolves donator player UTF-16 name from player save +0x55A6 based on specimen donation flag
    inline constexpr uintptr_t Museum_GetSpecimenDonatorName = 0x0076B970;

    // Checks if at least one specimen is donated across all 274 museum slots
    inline constexpr uintptr_t Museum_HasAnyDonations = 0x0076B9E8;

    // Iterates all 274 donation flag bytes and returns total number of donated specimens (0..274)
    inline constexpr uintptr_t Museum_GetTotalDonationCount = 0x0076BB88;

    // Returns true if all 67 fossil specimens have been donated
    inline constexpr uintptr_t Museum_CheckFossilsComplete = 0x0076BD24;

    // Returns packed 4-byte donation date (uint16_t year, uint8_t month, uint8_t day) for specimen
    inline constexpr uintptr_t Museum_GetSpecimenDonationDate = 0x0076BD80;

    // Returns true if all 72 insect specimens have been donated
    inline constexpr uintptr_t Museum_CheckInsectsComplete = 0x0076BE80;

    // Checks if specific museum exhibition room (IDs 0x4A..0x54) contains any donated specimens
    inline constexpr uintptr_t Museum_RoomHasAnyDonatedSpecimens = 0x0076BEDC;

    // Returns true if art gallery is complete (all 25 paintings + all 8 sculptures = 33)
    inline constexpr uintptr_t Museum_CheckArtGalleryComplete = 0x0076C14C;

    // Computes total museum completion percentage: (total_donations * 100) / 266
    inline constexpr uintptr_t Museum_CalculateOverallCompletionPercentage = 0x0076C1EC;

    // Computes aquarium completion percentage: (aquarium_donations * 100) / 102
    inline constexpr uintptr_t Museum_CalculateAquariumCompletionPercentage = 0x0076C22C;

    // Returns total count of fully completed museum wings (0..4: Paleontology, Insectarium, Aquarium, Art Gallery)
    inline constexpr uintptr_t Museum_GetCompletedWingCount = 0x0076C2E4;

    // Counts donated art pieces across 25 paintings and 8 sculptures (0..33)
    inline constexpr uintptr_t Museum_GetDonatedArtCount = 0x0076C3BC;

    // Computes paleontology completion percentage: (fossil_donations * 100) / 67
    inline constexpr uintptr_t Museum_CalculateFossilCompletionPercentage = 0x0076C448;

    // Computes insectarium completion percentage: (insect_donations * 100) / 72
    inline constexpr uintptr_t Museum_CalculateInsectCompletionPercentage = 0x0076C4C4;

    // Checks if all fossil parts belonging to a multi-part dinosaur skeleton group ID (<= 30) are donated
    inline constexpr uintptr_t Museum_CheckDinosaurSkeletonComplete = 0x0076C540;

    // Computes art gallery completion percentage: (art_donations * 100) / 33
    inline constexpr uintptr_t Museum_CalculateArtCompletionPercentage = 0x0076C5C8;

    // Returns donation flag byte (0=uncollected, 1..4=donated by player 0..3, 5=special/town donation)
    inline constexpr uintptr_t Museum_GetSpecimenDonationStatus = 0x0076C680;

    // Validates specimen category (0..5) and category-relative index bounds (fossil:67, fish:72, diving:30, insect:72, art_p:25, art_s:8)
    inline constexpr uintptr_t Museum_ValidateSpecimenIndex = 0x0076C72C;

    // Returns Nook mortgage cost for building or expanding a house room (Main 39.8k/98k/198k/298k, 2F 298k/498k/598k, Basement 428k/498k/598k, Left/Right/Back 348k/498k/598k).
    inline constexpr uintptr_t Town_GetRoomExpansionCost = 0x0076c7c8;

    // Verifies the CRC32 checksum of a save-file buffer. [audit 2026-09-07: length was wrongly claimed to be a variable-per-filetype DAT_ symbol; it's a hardcoded 0x25f8c at this call site — see functions/0076DFAC_*.md]
    inline constexpr uintptr_t Save_VerifySaveFileCrc32 = 0x0076dfac;

    // Thunk dispatcher for skeletal track relocation
    inline constexpr uintptr_t Gfx_Anim_Thunk_RelocateSkeletalAnimation = 0x0076e92c;

    // Retrieves 16-byte animation record by index from 630-animation array
    inline constexpr uintptr_t HumanAnim_GetAnimationRecordByIndex = 0x0076e96c;

    // Fetches APT service handle for App module
    inline constexpr uintptr_t Core_GetAppServicePointer = 0x007b0ba0;

    // Allocates 516 bytes and invokes constructor for BsHandItem
    inline constexpr uintptr_t Actor_Factory_CreateBsHandItem = 0x007ea090;

} // namespace acnl::symbols
