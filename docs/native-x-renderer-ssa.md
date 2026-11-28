# NativeXRenderer in Spyro's Adventure (feasibility test)

[NativeXRenderer](https://github.com/Panchovix/NativeXRenderer) draws a ReXGlue game's Direct3D calls natively
(Vulkan, DiligentCore) instead of emulating the Xbox 360 GPU (EDRAM, resolves, 4x MSAA). Other ports measured
38–56 % less GPU time than the Xenos path. This document records what the test found for this game. The game side is
`src/native_x_renderer_ssa.cpp`; it is built only with `-DSSA_NATIVE_X_RENDERER_DIR=<checkout>`.

## SDK

NativeXRenderer needs eight changes to the SDK (changes 26–33 of ElGuslml/rexglue-sdk's `recomp` branch: the draw
observer, the sync-only command processor, queries, gamma, fractional scale, renderer thread, merged ranges, swap
count). They are cherry-picked onto the `native-renderer` branch of rexglue-sdk-android. Conflicts: the gamma
ramp's members next to ours (both kept), `RequestRanges` (we had the same change: ours kept), `VdSwap` (both the swap
note and our frame-rate throttle kept).

## The D3D library

XDK 2.0.20500 (`D3D9LTCG`: link-time code generation, many setters inlined into the engine). The library sits at
about `0x8228F000`–`0x822B8000` (`tools/ppc_index.py`, `pm4_consts.py`, `fn_summary.py` of NativeXRenderer).

**Device layout:** Guitar Hero: Metallica's (XDK 7978) up to the end of the register shadow: the draw's flush
(`sub_8229B170`) uploads `+0` (VS constants to `+1920`), `+8` (PS constants to `+6016`), `+16` (groups `0x2200`
`+10548`, `0x2180` `+10528`, `0x2000` `+10368`, `0x2100` `+10444`, the program through `sub_822A5E08`), `+24`
(fetch slots in the low half, `0x2280` `+10596`), `+32` (`0x2380` `+10832`, bool/loop `+10112`, `0x2300` `+10680`).
The fence/flag block is GH's + 128 (fence `+11036`, write-back `+11024`, flags `+11068`), the current objects GH's
+ 240. The resource objects are GH's.

| Field | Offset | Evidence |
|---|---|---|
| Vertex declaration | `+12680` | SetVertexDeclaration `0x822907D8` (`stw r4`), `+16 |= 0x80000` |
| Index buffer | `+12684` | SetIndices `0x8229A03C`; read by both indexed draws |
| Render targets RT0–3 | `+12688` | SetRenderTarget `addi r11,r4,3172` (`0x8229A054`) |
| Depth stencil | `+12704` | SetDepthStencilSurface `0x8229A3F0` |
| Vertex buffers | `+12708 + 4·s` | SetStreamSource `addi r11,r29,3177` (`0x82299F08`); stride bytes `+12776 + s` |
| Textures | `+12792 + 4·i` | SetTexture `addi r11,r4,3198` (`0x8229E10C`) |
| Viewport (floats) | `+12896` | Float setter `0x82297930` |
| Scissor | `+12924` | SetScissorRect `sub_82299D20` |
| Pixel / vertex shader | `+12940` / `+12944` | `0x822902D4` / `0x82290698` |
| Predication mask | `+12956` | SetPredication `0x822AE708` |
| Tile count, rects | `+12996`, `+13000` | BeginTiling `0x822AE794`, `0x822AE7BC`–`0x822AE7FC` |
| Inline draw end | `+13716` | BeginVertices `0x8229ACF8`; DrawVerticesUP `0x8229AD48` |
| Surface size | `+36`, width−1 bits 18–31, height−1 bits 3–17 | ClearF `0x822AE4F4`–`0x822AE508` |

**Entry points:** see the hook file. Differences from the mapped games:

- **BeginTiling** takes `(dev, count, rects, …)`, with no flags argument: the hook shifts the arguments for
  NativeXRenderer and restores them for the game.
- **Clear** (`sub_822AE460`) takes `(dev, flags, D3DCOLOR, Z, stencil)` (no rects) and only unpacks the color for
  ClearF (`sub_822AE4C8`): only ClearF is hooked.
- Two more draws: `sub_8229B5E8` / `sub_8229BA88` split vertex/index counts over 65535 into several `DRAW_INDX`
  packets (the engine's DrawPrimitive / DrawIndexedPrimitive through its table at `0x8262B3D0`/`0x8262B430`).
- The engine reaches most of the library through its own render interface (function tables at
  `0x8262B3xx`–`0x8262D7xx`), so many entry points have no direct call sites.
- Buffers are unlocked through the common unlock `sub_822966B8` straight from the engine (LTCG): FlushCpuRange
  (`sub_822AF8C8`) is hooked instead of typed buffer unlocks.
- No occlusion queries (no `EVENT_WRITE_ZPD` builder).
- Present (`sub_822A95C0`) is the only caller of `VdSwap`; Swap is `sub_822A9088`.

## Status

- [x] SDK changes on a branch
- [x] D3D layer mapped (first pass, from the code; not yet verified at run time)
- [x] Builds on Windows (three more SDK changes: change 73's dynamic scale, sync_only_lean, and the texture
      cache's resolve-copy hook from change 19; NativeXRenderer as of Panchovix/NativeXRenderer c043285)
- [x] Trace: in the hub about 3,200 DrawIndexedVertices, 42 resolves, 226 SetRenderTarget per frame; no
      BeginTiling (the engine does not tile)
- [ ] Observer: only the first draw of the verified frame is attributed to it (100 % of that one match); the GPU
      leaves the frame's command buffer window after it (`left the window` diagnostic). Not solved yet.
- [x] First frames with `--native_x_renderer=true` (PC, RTX 3080, 1920x1080): no crash through the test route;
      menus, the save select and the portal's figure screen look right
- [ ] The hub: the 3D scene comes out dark and mostly missing, the dialogue box striped (render-to-texture
      or post-processing chain; the shadows also depend on a CPU readback of a resolve, which the native path
      does not do yet)
- [ ] Performance A/B against the Xenos path
- [ ] Android (DiligentCore on the NDK, Turnip)

## What the hub needed (2026-11-27)

- **Command buffers** (XDK D3DCommandBuffer): the engine records meshes once (Begin `sub_822A6BC8`, End
  `sub_822A6FB8`) and runs them every frame (Run `sub_822A73D8`, about 145-200 a frame). Added to NativeXRenderer:
  the recorded draws are kept per buffer and drawn again at each run, with the state Run flushed; the shadow ranges
  the tracker adds to a recorded draw are dropped (a buffer inherits the device's state when it runs). With this the
  G-buffer (normals, depth, material) is complete.
- **4x MSAA over 1x**: the light stencil is marked through a 560x352 4x MSAA depth surface over the 1120x704 1x depth
  at the same EDRAM base. Added: such a surface draws into the 1x target at twice its scale ("twin").
- **Color over depth, red only**: the game writes the stencil byte as the red channel of a k_8_8_8_8 target at the
  depth's base. Added: the carry takes only the channels the draws wrote; red goes into the stencil (eight passes
  with write masks, no stencil export needed).
- **Remaining blocker**: the library runs a depth pass of the scene that writes stencil 1 (RB_DEPTHCONTROL 0x8767 /
  0x8737, reference 1), in type-0 packets the state tracker does not see (traced on the GPU side with
  `NXR_DEBUG_REG`; about 1,600 writes a frame, between and inside the hooked calls, often right after segment
  changes). Without it the lights (stencil test "not 0") draw nothing and the hub is dark. With the stencil test off
  (`NXR_DEBUG_NO_STENCIL=1`) the hub looks right (lights, shadows, HUD, dialogue). A heuristic that marks stencil 1
  for draws that write depth (`NXR_STENCIL_MARK=1`) lights part of the scene.
- The robust way out is probably to draw from the command processor's own register file at each GPU draw (the
  SDK's draw observer already delivers it), instead of rebuilding the state from the calls.

## Register mode (2026-11-28)

`--native_x_renderer_cp=true`: NativeXRenderer draws on the SDK's GPU thread from the command processor's own
register file (the SDK's new `NativeRenderer` callbacks while host rendering is off), so predication, the library's
automatic Z pass, command buffers and the game's own packets are all right without modelling them. The game's
thread only notes surface sizes (SetRenderTarget, SetDepthStencilSurface), resolve destination textures (Resolve,
Present) and clears (ClearF, done when the GPU reaches their packets: the library clears through aliased surfaces).
Result: the hub renders like the Xenos path (lights, shadows, stencil). Cutscenes are partly darker (not looked at).

Measured on the PC (RTX 3080, Ryzen 7 5700X3D), the hub at 1120x704 (scale 1):

| | Xenos path | NativeXRenderer (register mode) |
|---|---|---|
| GPU per frame | about 5.8 ms | about 4.9 ms (-15 %) |
| Frame rate, no limit, no vsync | 60 (the game's cap) | 53.6 |
| Renderer CPU per frame (GPU thread) | | about 13 ms |

The game uses little MSAA, so little EDRAM emulation goes away; NativeXRenderer's per-draw CPU cost on the GPU thread
(about 3,700 draws a frame with the Z pass) is higher than the Xenos backend's. On a CPU-bound device (Ayn Thor at 60
FPS) this would be slower, on a GPU-bound one (the tablet) at most about 15 % faster.

Test captures: `--native_x_renderer_capture_at=<present numbers>` (added to NativeXRenderer for these tests)
writes `nxr_capture_<n>.ppm`; the script's `shot` only sees the Xenos presenter.
