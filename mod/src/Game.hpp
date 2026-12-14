// Connected Textures for LeviLauncher - Minecraft Bedrock 1.26.60 / 1.26.62 / 1.26.70 (arm64) bindings.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

namespace game {

// ------------------------------------------------------------------ signatures
// Most patterns are copied verbatim from BedrockTools 1.5.9 (MIT License,
// Copyright (c) 2026 RadiantByte; github.com/QYCottage/BedrockTools). Using identical pattern strings lets
// Preloader's signature cache hand back the right address even if BedrockTools
// already hooked (and so patched) one of these functions.
// pattern2670 is tried when pattern does not match. Those come from the BedrockTools commit that added
// 1.26.70 (6994a1f); offset2670 is added to the matched address, as BedrockTools does.
struct SigDef {
    const char* name;
    const char* pattern;
    bool required;
    const char* pattern2670 = nullptr;
    int offset2670 = 0;
};

enum Sig : int {
    Sig_FaceDown,
    Sig_FaceUp,
    Sig_FaceNorth,
    Sig_FaceSouth,
    Sig_FaceWest,
    Sig_FaceEast,
    Sig_GetTexture,
    Sig_PaneTessellate,
    Sig_UseNewTessellation,
    Sig_RenderChunkBuild,
    Sig_GetBlock,
    Sig_UvCopy,
    Sig_UvDtor,
    Sig_VertexUV,
    Sig_GraphicsForBlock,
    Sig_GetBiome,
    Sig_GetTextureNoPos,
    Sig_GetTextureForBlock,
    Sig_BlockVariant,
    Sig_TessellateWorld,
    Sig_TessellateCube,
    Sig_Count
};

inline constexpr SigDef kSigs[Sig_Count] = {
    {"BlockTessellatorTessellateFaceDown", "? ? ? D1 ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 ? ? ? 91 F6 03 03 AA ? ? ? F9 F5 03 02 AA F4 03 00 AA F3 03 01 AA ? ? ? F8 ? ? ? 39 ? ? ? 39 1F 01 00 71 98 00 8A 9A ? ? ? 37 ? ? ? 39 ? ? ? 34 ? ? ? F9 ? ? ? B4 ? ? ? F9 ? ? ? 91 ? ? ? 91 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? 91 ? ? ? ? ? ? ? F9 ? ? ? 3D ? ? ? F9 ? ? ? 52 ? ? ? 3D ? ? ? 39 E0 03 13 AA E1 03 1F 2A", true},
    {"BlockTessellatorTessellateFaceUp", "? ? ? D1 ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 ? ? ? 91 F6 03 03 AA ? ? ? F9 F5 03 02 AA F4 03 00 AA F3 03 01 AA ? ? ? F8 ? ? ? 39 ? ? ? 39 1F 01 00 71 98 00 8A 9A ? ? ? 37 ? ? ? 39 ? ? ? 34 ? ? ? F9 ? ? ? B4 ? ? ? F9 ? ? ? 91 ? ? ? 91 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? 91 ? ? ? ? ? ? ? F9 ? ? ? 3D ? ? ? F9 ? ? ? 52 ? ? ? 3D ? ? ? 39 E0 03 13 AA ? ? ? 52", true},
    {"BlockTessellatorTessellateFaceNorth", "? ? ? D1 ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? F9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 ? ? ? 91 F6 03 03 AA ? ? ? F9 F5 03 02 AA F4 03 00 AA F3 03 01 AA ? ? ? F8 ? ? ? 39 ? ? ? 39 1F 01 00 71 98 00 8A 9A ? ? ? 37 ? ? ? 39 ? ? ? 34 ? ? ? F9 ? ? ? B4 ? ? ? F9 ? ? ? 91 ? ? ? 91 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? 91 ? ? ? ? ? ? ? F9 ? ? ? 3D ? ? ? F9 ? ? ? 52 ? ? ? 3D ? ? ? 39 E0 03 13 AA ? ? ? 52 ? ? ? ? ? ? ? 2D ? ? ? BD ? ? ? 2D ? ? ? BD ? ? ? BD 04 38 22 1E 61 38 21 1E ? ? ? BD A5 08 24 1E 04 08 24 1E C6 08 21 1E E7 08 21 1E ? ? ? BD 28 20 20 1E 4B 28 24 1E 49 28 25 1E 68 38 26 1E 6A 38 27 1E ? ? ? 54 ? ? ? BD 48 20 20 1E ? ? ? 54 ? ? ? BD 48 20 20 1E ? ? ? 54 ? ? ? BD 48 20 20 1E ? ? ? 54 ? ? ? 39 ? ? ? 34 ? ? ? 91 E0 03 13 AA ? ? ? ? ? ? ? BD ? ? ? BD ? ? ? BD ? ? ? 52 ? ? ? BD 2B 40 20 1E ? ? ? 39 ? ? ? 39 ? ? ? 91 E1 03 16 AA ? ? ? 71 08 15 9F 1A 1F 01 00 71 6C 1D 29 1E", true},
    {"BlockTessellatorTessellateFaceSouth", "? ? ? D1 ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? F9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 ? ? ? 91 F6 03 03 AA ? ? ? F9 F5 03 02 AA F4 03 00 AA F3 03 01 AA ? ? ? F8 ? ? ? 39 ? ? ? 39 1F 01 00 71 98 00 8A 9A ? ? ? 37 ? ? ? 39 ? ? ? 34 ? ? ? F9 ? ? ? B4 ? ? ? F9 ? ? ? 91 ? ? ? 91 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? 91 ? ? ? ? ? ? ? F9 ? ? ? 3D ? ? ? F9 ? ? ? 52 ? ? ? 3D ? ? ? 39 E0 03 13 AA ? ? ? 52 ? ? ? ? ? ? ? 2D ? ? ? BD ? ? ? 2D ? ? ? BD ? ? ? BD 04 38 22 1E 61 38 21 1E ? ? ? BD A5 08 24 1E 04 08 24 1E C6 08 21 1E E7 08 21 1E ? ? ? BD 28 20 20 1E 4A 28 24 1E 49 28 25 1E", true},
    {"BlockTessellatorTessellateFaceWest", "? ? ? D1 ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? F9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 ? ? ? 91 F6 03 03 AA ? ? ? F9 F5 03 02 AA F4 03 00 AA F3 03 01 AA ? ? ? F8 ? ? ? 39 ? ? ? 39 1F 01 00 71 98 00 8A 9A ? ? ? 37 ? ? ? 39 ? ? ? 34 ? ? ? F9 ? ? ? B4 ? ? ? F9 ? ? ? 91 ? ? ? 91 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? 91 ? ? ? ? ? ? ? F9 ? ? ? 3D ? ? ? F9 ? ? ? 52 ? ? ? 3D ? ? ? 39 E0 03 13 AA ? ? ? 52 ? ? ? ? ? ? ? 2D ? ? ? BD ? ? ? 2D ? ? ? BD ? ? ? BD 04 38 22 1E 61 38 21 1E ? ? ? BD A5 08 24 1E 04 08 24 1E C6 08 21 1E E7 08 21 1E ? ? ? BD 28 20 20 1E 4B 28 24 1E 49 28 25 1E 68 38 26 1E 6A 38 27 1E ? ? ? 54 ? ? ? BD 48 20 20 1E ? ? ? 54 ? ? ? BD 48 20 20 1E ? ? ? 54 ? ? ? BD 48 20 20 1E ? ? ? 54 ? ? ? 39 ? ? ? 34 ? ? ? 91 E0 03 13 AA ? ? ? ? ? ? ? BD ? ? ? BD ? ? ? BD ? ? ? 52 ? ? ? BD 2B 40 20 1E ? ? ? 39 ? ? ? 39 ? ? ? 91 E1 03 16 AA ? ? ? 71 08 15 9F 1A 1F 01 00 71 6D 1D 29 1E", true},
    {"BlockTessellatorTessellateFaceEast", "? ? ? D1 ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? F9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 ? ? ? 91 F6 03 03 AA ? ? ? F9 F5 03 02 AA F4 03 00 AA F3 03 01 AA ? ? ? F8 ? ? ? 39 ? ? ? 39 1F 01 00 71 98 00 8A 9A ? ? ? 37 ? ? ? 39 ? ? ? 34 ? ? ? F9 ? ? ? B4 ? ? ? F9 ? ? ? 91 ? ? ? 91 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? 91 ? ? ? ? ? ? ? F9 ? ? ? 3D ? ? ? F9 ? ? ? 52 ? ? ? 3D ? ? ? 39 E0 03 13 AA ? ? ? 52 ? ? ? ? ? ? ? 2D ? ? ? BD ? ? ? 2D ? ? ? BD ? ? ? BD 04 38 22 1E 61 38 21 1E ? ? ? BD A5 08 24 1E 04 08 24 1E C6 08 21 1E E7 08 21 1E ? ? ? BD 28 20 20 1E 4A 28 24 1E 48 28 25 1E", true},
    {"BlockGraphicsGetTexture", "? ? ? D1 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 54 D0 3B D5 ? ? ? D2 F3 03 01 AA", true},
    {"BlockTessellatorTessellateDoubleThinFenceInWorld", "? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 ? ? ? D1 5B D0 3B D5 ? ? ? F9 ? ? ? F8 ? ? ? F9 ? ? ? B4 ? ? ? 39", true,
     "? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 ? ? ? D1 ? ? ? B9 48 D0 3B D5"},
    {"BlockTessellatorPipelineUseNewTessellation", "? ? ? A9 ? ? ? A9 FD 03 00 91 F4 03 01 2A F3 03 00 AA ? ? ? ? ? ? ? 36 ? ? ? 36", true},
    {"RenderChunkBuilderBuild", "? ? ? FC ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 ? ? ? D1 ? ? ? B9 48 D0 3B D5 F3 03 05 AA", true,
     "48 D0 3B D5 F3 03 05 AA FA 03 04 2A ? ? ? F9 F6 03 03 2A FC 03 00 AA", -36},
    {"BlockSourceGetBlockForTessellation", "? ? ? 71 ? ? ? 54 ? ? ? 35 ? ? ? F9 ? ? ? F9 40 00 1F D6 ? ? ? F9 ? ? ? F9", true},
    {"TextureUVCoordinateSetCopyCtor", "? ? ? A9 ? ? ? A9 FD 03 00 91 ? ? ? 3C ? ? ? 3D F4 03 01 AA F3 03 00 AA ? ? ? 3C ? ? ? 3D ? ? ? B9 ? ? ? B9 E8 03 01 AA", true},
    {"TextureUVCoordinateSetDtor", "? ? ? 39 ? ? ? 37 C0 03 5F D6 ? ? ? F9 ? ? ? ? ? ? ? ? ? ? ? F9 ? ? ? B4 40 01 67 9E", true},
    {"VertexUV (Connected Textures)", "FD 7B BE A9 F4 4F 01 A9 FD 03 00 91 02 10 2E 1E E3 03 22 1E F3 03 01 AA 03 10 2E 1E 10 20 22 1E ? ? ? ? 30 20 22 1E ? ? ? ? 08 50 46 39 03 8C 01 BD ? ? ? ?", true},
    // "09 ? 4? F9" is `ldr x9, [x8, #page offset]` reading a global's bucket count. The offset moves
    // whenever the game is relinked (0x238 in 1.26.60, 0x878 in 1.26.62), so only the opcode is matched.
    {"GraphicsForBlock (Connected Textures)", "FD 7B BE A9 F3 0B 00 F9 FD 03 00 91 F3 03 00 AA ? ? ? ? ? ? ? ? F3 0B 40 F9 FD 7B C2 A8 C0 03 5F D6 E0 03 13 AA ? ? ? ? ? ? ? ? E0 03 13 AA ? ? ? ? ? ? ? ? 09 ? 4? F9 ? ? ? ? 20 01 67 9E 08 00 40 B9 00 58 20 0E", true},
    {"BlockSourceGetBiome", "? ? ? D1 ? ? ? A9 ? ? ? F9 ? ? ? A9 ? ? ? 91 55 D0 3B D5 F3 03 00 AA F4 03 01 AA ? ? ? F9 ? ? ? F9 ? ? ? F9 ? ? ? F9 00 01 3F D6", false},
    // Additional classic render paths verified in both supplied Android binaries (BINDINGS.md).
    {"BlockGraphicsGetTextureNoPos", "FF 03 01 D1 FD 7B 02 A9 F3 1B 00 F9 FD 83 00 91 53 D0 3B D5 68 16 40 F9 A8 83 1F F8 08 A4 45 A9 29 01 08 EB 20 03 00 54 6A 74 91 D2 29 FD 44 93 0B 00 80 92 CA 45 B7 F2 0A 5D D4 F2 6A D1 E5 F2 29 2D 0A 9B 0A 16 80 52 3F 01 01 EB 29 31 81 9A 28 21 0A 9B 6A 55 95 52 4A 55 B5 72 08 25 45 A9 29 01 08 CB 29 FD 43 D3 29 7D 0A 1B 3F 01 00 71 4D 01 00 54 3F 01 02 6B 0A 03 80 52 49 80 9F 1A 28 21 AA 9B", true},
    // Inlined into its callers in 1.26.70 (BINDINGS.md), so it is optional.
    {"BlockGraphicsGetTextureForBlock", "FF 43 01 D1 FD 7B 02 A9 F5 1B 00 F9 F4 4F 04 A9 FD 83 00 91 55 D0 3B D5 F3 03 00 AA E0 03 02 AA A8 16 40 F9 F4 03 01 AA A8 83 1F F8", false},
    {"BlockGetVariant", "E1 03 00 AA 00 34 40 F9 08 00 40 F9 02 A1 41 F9 40 00 1F D6", true},
    {"BlockTessellatorTessellateInWorld", "FF 83 06 D1 FD 7B 14 A9 FC 6F 15 A9 FA 67 16 A9 F8 5F 17 A9 F6 57 18 A9 F4 4F 19 A9 FD 03 05 91 5A D0 3B D5 F7 03 04 2A F4 03 03 AA", true},
    {"BlockTessellatorTessellateBlockInWorld", "? ? ? D1 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 53 D0 3B D5 F9 03 05 AA", true},
};

}  // namespace game

namespace game {

// ------------------------------------------------------------------ layouts (1.26.60, arm64; unchanged in 1.26.62;
// 1.26.70 only changes how HashedString stores its text)
namespace off {
// BlockTessellator
inline constexpr size_t BT_Region = 0x8;              // BlockSource*
inline constexpr size_t BT_InternalTexture = 0x18;    // TextureUVCoordinateSet (forced texture, e.g. breaking cracks)
inline constexpr size_t BT_UseInternalTexture = 0x71; // bool
inline constexpr size_t BT_XFlipTexture = 0x74;       // bool
inline constexpr size_t BT_FlipFace = 0x174;          // uint8_t[6]
inline constexpr uint8_t FlipDontRotate = 5;
// RenderChunkBuilder owns a BlockTessellator; its region is assigned during build.
inline constexpr size_t Builder_Tessellator = 0x10;
// HashedString: hash, then the text at +8. Until 1.26.62 the text is a std::string; 1.26.70 makes it a
// std::variant<std::string, std::string_view>, whose index follows at HashedString+0x20.
inline constexpr size_t HashedString_Text = 0x8;
inline constexpr size_t HashedString_Kind = 0x20;
// Biome::mHash (a HashedString).
inline constexpr size_t Biome_Name = 0x190;
// Block -> BlockLegacy -> HashedString name
inline constexpr size_t Block_Legacy = 0x68;
inline constexpr size_t Legacy_Name = 0xC8;           // HashedString (full name)
inline constexpr size_t Legacy_Name_2670 = 0xD0;
// TextureUVCoordinateSet (0x58 bytes)
inline constexpr size_t UV_U0 = 0x4, UV_V0 = 0x8, UV_U1 = 0xC, UV_V1 = 0x10;
inline constexpr size_t UV_W = 0x14, UV_H = 0x16;     // uint16 texture size in pixels
inline constexpr size_t UV_Path = 0x28;               // std::string (ResourceLocation path)
inline constexpr size_t UV_Isotropic = 0x50;          // IsotropicFaceData::mTextureIsotropic
inline constexpr size_t UV_Size = 0x58;
// BlockGraphics: std::vector<FaceItem 0xB0> at +0x58; FaceItem: std::vector<std::vector<UV>> at +0x50
inline constexpr size_t BG_Faces = 0x58;
inline constexpr size_t BG_FaceItemSize = 0xB0;
inline constexpr size_t FaceItem_Variants = 0x50;
}  // namespace off

// ------------------------------------------------------------------ function types
using FaceFn = void (*)(void* bt, void* tess, const void* block, const float* pos, const void* tex);
using GetTextureFn = const void* (*)(void* graphics, const int* pos, size_t face, uint32_t variant);
using GetTextureNoPosFn = const void* (*)(void* graphics, size_t face, uint32_t variant);
using GetTextureForBlockFn = const void* (*)(void* graphics, size_t face, const void* block);
using BlockVariantFn = uint32_t (*)(const void* block);
using TessellateWorldFn = bool (*)(void* bt, void* tess, const void* block, const int* pos, bool cache);
using TessellateCubeFn = bool (*)(void* bt, void* tess, const void* block, const int* pos, uintptr_t faces, const void* air);
using PaneFn = bool (*)(void* bt, void* tess, const void* block, const int* pos, int32_t arg);
using UseNewFn = bool (*)(const void* block, bool onlyNew);
using BuildFn = void (*)(void* builder, void* geometry, bool transparentLeaves, int32_t lighting, bool forExport,
                         const void* lightingCaps);
using GetBiomeFn = const void* (*)(void* region, const int* pos);
using GetBlockFn = const void* (*)(void* region, const int* pos, int32_t layer);
using UvCopyFn = void* (*)(void* dst, const void* src);
using UvDtorFn = void (*)(void* uv);
using VertexUVFn = void (*)(void* tess, const float* pos, float u, float v);
using GraphicsForBlockFn = void* (*)(const void* block);

template <class T>
inline T& at(void* base, size_t offset) { return *reinterpret_cast<T*>(static_cast<char*>(base) + offset); }
template <class T>
inline const T& at(const void* base, size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const char*>(base) + offset);
}

inline const void* legacyOf(const void* block) { return block ? at<const void*>(block, off::Block_Legacy) : nullptr; }

// Text of the HashedString at `object + offset`. `variant` selects the 1.26.70 layout.
inline std::string_view hashedText(const void* object, size_t offset, bool variant) {
    const void* text = static_cast<const char*>(object) + offset + off::HashedString_Text;
    if (!variant) return *static_cast<const std::string*>(text);
    const uint32_t kind = at<uint32_t>(object, offset + off::HashedString_Kind);
    if (kind == 0) return *static_cast<const std::string*>(text);
    if (kind == 1) return *static_cast<const std::string_view*>(text);
    return {};
}

inline const std::string* uvPath(const void* uv) { return &at<std::string>(uv, off::UV_Path); }

}  // namespace game
