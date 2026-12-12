# Conditional texture binding verification

The optional `BlockSourceGetBiome` pattern is taken from the MIT-licensed
[BedrockTools signatures](https://github.com/QYCottage/BedrockTools/blob/c03d3ae0c9022557de0acdf0d94e373e0b9e0579/src/core/memory/Signatures.cpp).
It resolved exactly once in each user-supplied arm64 `libminecraftpe.so`:

| Minecraft | SHA-256 | getBiome VA |
| --- | --- | --- |
| 1.26.60 | `6c7b409d832e182537c0b1dbb8cc3c92f60b7795db7ea5e9f626fb6d6cb8c77f` | `0x1037ad4c` |
| 1.26.62 | `2a915cf07bd165c5f939b02b36ee756878a63c4489f4971fb14e6e7bdf39216b` | `0x1037b438` |

Both implementations accept a concrete BlockSource and a BlockPos, fetch the chunk
through vtable offset `0x138`, and return a Biome reference. `BlockTessellator::mRegion`
is a **BlockSource pointer**, not merely IConstBlockSource. This agrees with
[BedrockTools' wrapper](https://github.com/QYCottage/BedrockTools/blob/c03d3ae0c9022557de0acdf0d94e373e0b9e0579/include/bedrocktools/sdk/render/BlockTessellator.hpp)
and LeviLamina's generated BlockTessellator header.

The biome filter caller at `0xffede30` (26.60) / `0xffee51c` (26.62) passes the
returned Biome's `+0x190` member to HashedString's hash accessor. HashedString's
string accessor adds 8, confirming `Biome_Name=0x198`. The nearby accessors read the
libc++ string layout at +8/+16/+24. Biome ID loads at `+0x168` independently agree
with the generated Biome member layout, although this mod uses the name.

RenderChunkBuilder owns its BlockTessellator at `+0x10`. The existing build
signature's disassembly reads that member and assigns its region during the build
(26.62: reads at `0xa9c4b80` and `0xa9c4d34`, setter call at `0xa9c4d3c`). Therefore
thread state retains the tessellator, **not an early snapshot of its region**.
Texture lookup reads the current `mRegion` at `+0x8`, after the game sets it.
Nested build calls restore the previous thread-local tessellator.

Only the biome signature is optional. A missing binding skips biome rules rather
than disabling unrelated connected textures. These binary inspections do not
replace in-game testing or guarantee compatibility with later Minecraft builds.

## Position-free lookups (1.3.1)

The earlier hook covered only `getTexture(BlockPos const&, slot, variant)`.
Other classic renderers call position-free overloads, which select variation zero
and bypass that hook. 1.3.1 hooks all three texture accessors, and captures the live
BlockTessellator and BlockPos at `tessellateInWorld` and `tessellateBlockInWorld`.
Nested scopes restore both pointers; inventory/export calls still require the
existing terrain-build guard before conditional rules can run.

All five added signatures resolve uniquely in both binaries above:

| Binding | 26.60 VA | 26.62 VA |
| --- | --- | --- |
| getTexture(slot, variant) | `0xab119a0` | `0xab11ce0` |
| getTexture(slot, Block const&) | `0xab11b6c` | `0xab11eac` |
| Block::getVariant | `0x109f7f30` | `0x109f861c` |
| tessellateInWorld | `0xaa62a0c` | `0xaa62d4c` |
| tessellateBlockInWorld | `0xaa5d104` | `0xaa5d444` |

The first position-free accessor has several nearly identical neighboring
functions. Its pattern includes the `FaceItem +0x50` variants access and the
`umaddl x8` result, distinguishing the UV-returning method from vector-returning
and carried-texture methods. Block::getVariant dispatches through BlockLegacy's
vtable slot `0x340`; the by-block hook uses that accessor rather than assuming
variant zero. The world entry's AArch64 arguments are `(this, Tessellator&, Block
const&, BlockPos const&, bool)`; the cube entry additionally takes a 64-bit face
mask and an AirAndSimpleBlockBits pointer.

Fire is shape 3 in the world dispatcher. In 26.62 the branch at `0xaa63420`
invokes `tessellateFireInWorld` at `0xaa686f0`, which calls the position-taking
texture getter at `0xaa688e8` (slot 1) and `0xaa68900` (slot 0). Thus the missing
position-free hook alone does **not** explain the supplied fire pack. The converter
now emits unambiguous six-face aliases and restores vanilla flipbooks on the new
aliases' base variations. Bounded status diagnostics report actual biome/neighbor
names and whether filters matched, to support device diagnosis without claiming
an observed in-game fix.

## Minecraft 1.26.70 (1.6.3)

Checked statically in these user-supplied arm64 `libminecraftpe.so` files:

| Minecraft | SHA-256 |
| --- | --- |
| 1.26.66.01 | `86e3383be5a1fc34c109ab77fe5e29bcbe9e91c4de4a96bf497cfa89595a0604` |
| 1.26.70.03 | `4058988bd6af48371201d46ef54795a495f44d33b9bc87a00223654f89072c26` |

All 21 patterns used up to 1.6.2 resolve exactly once in 1.26.66.01. In 1.26.70.03,
18 still resolve exactly once. The pane and chunk-build functions changed; their new
patterns come from
[BedrockTools' 1.26.70 commit](https://github.com/QYCottage/BedrockTools/commit/6994a1f)
and resolve once each (the build pattern starts 36 bytes into the function).

| Binding | 1.26.66.01 VA | 1.26.70.03 VA |
| --- | --- | --- |
| tessellateFaceDown | `0xaa5fa04` | `0x9fed6c4` |
| tessellateFaceUp | `0xaa602dc` | `0x9fee15c` |
| tessellateFaceNorth | `0xaa60bb4` | `0x9feea34` |
| tessellateFaceSouth | `0xaa614dc` | `0x9fef35c` |
| tessellateFaceWest | `0xaa61df4` | `0x9fefc74` |
| tessellateFaceEast | `0xaa626f8` | `0x9ff0578` |
| getTexture(pos, slot, variant) | `0xab12328` | `0x9fe65c4` |
| tessellateDoubleThinFenceInWorld | `0xaa6f408` | `0x9ffcb5c` |
| useNewTessellation | `0xaa5c2e0` | `0x9fe7dd4` |
| RenderChunkBuilder::build | `0xa9c4e84` | `0x9f29690` |
| getBlockForTessellation | `0x10371f7c` | `0xfc9f9c4` |
| TextureUVCoordinateSet copy | `0xb0c9418` | `0xa60b96c` |
| TextureUVCoordinateSet dtor | `0xab049f8` | `0x9fd8f9c` |
| vertexUV | `0xac2c3fc` | `0xa1c9684` |
| graphicsForBlock | `0xab04b1c` | `0x9fd90c0` |
| getBiome | `0x1037b980` | `0xfca98a4` |
| getTexture(slot, variant) | `0xab12050` | `0x9fe63f8` |
| getTexture(slot, Block const&) | `0xab1221c` | inlined |
| Block::getVariant | `0x109f8b64` | `0x10381dc4` |
| tessellateInWorld | `0xaa630bc` | `0x9ff0f3c` |
| tessellateBlockInWorld | `0xaa5d7b4` | `0x9fea184` |

Layouts in 1.26.70:

* `HashedString` text is now `std::variant<std::string, std::string_view>` at +8 with
  the index at +0x20 (the string accessor at `0x136277f4` dispatches on it; index 0
  decodes a libc++ string, index 1 loads pointer and length).
* BlockLegacy's full name moved from +0xC8 to +0xD0 (`useNewTessellation` and other
  callers of the accessor read `Block+0x68`, then +0xD0).
* `Biome::mHash` stays at +0x190.
* The face functions and the UV copy/dtor, vertexUV, getBlock and getVariant code
  match 1.26.66.01 apart from relocated addresses, so the tessellator and UV offsets
  are unchanged. `RenderChunkBuilder` still holds its tessellator pointer at +0x10.

`tessellateBlockInWorld` now asks a helper at `0x9fedf9c` for each face texture. It
tail-calls the hooked position-taking getter unless the tessellator byte at +0x7C is
set (the pane code uses that byte to select full brightness, so it looks like the GUI
path). The by-block accessor is inlined into the renderers that called it, which
therefore keep the base texture there. None of this has been run in game yet.
