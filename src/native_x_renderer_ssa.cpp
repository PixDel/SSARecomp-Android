// NativeXRenderer for Skylanders: Spyro's Adventure (XDK 2.0.20500): the game's D3D entry points and its D3D
// device and object layouts. Experimental (a feasibility test); the evidence is in docs/native-x-renderer-ssa.md.
//
// The XDK Direct3D library is linked into default.xex at about 0x8228F000-0x822B8000. The device layout is
// Guitar Hero: Metallica's (XDK 7978) up to the end of the register shadow; the fence/flag block is GH's + 128 and
// the block of current objects GH's + 240. The resource objects are GH's (POTCAWE's). The engine reaches most of
// the library through its own render interface (function tables at 0x8262B3xx-0x8262D7xx), so many entry points
// have no direct callers; the hooks are on the functions themselves and see every call.
//
// The hooks only run the original function unless a NativeXRenderer feature is on (--native_x_renderer_trace,
// --native_x_renderer_verify, --native_x_renderer).

#include "native_x_renderer_ssa.h"

#include <native_x_renderer/hooks.h>

// Draws. DrawVerticesUP (sub_8229AD10) is BeginVertices + memcpy + an inlined end ([dev+48] = [dev+13716]); the
// engine's own BeginVertices user sub_82133120 inlines the same end: inline_draw_end commits both.
// sub_8229B5E8 / sub_8229BA88 are DrawVertices / DrawIndexedVertices that split counts over 65535 into several
// DRAW_INDX packets (the engine's DrawPrimitive / DrawIndexedPrimitive, from its table at 0x8262B3D0/0x8262B430).
NATIVE_X_RENDERER_HOOK(8229B170, DrawIndexedVertices)
NATIVE_X_RENDERER_HOOK(8229BA88, DrawIndexedVertices)
NATIVE_X_RENDERER_HOOK(8229AD58, DrawVertices)
NATIVE_X_RENDERER_HOOK(8229B5E8, DrawVertices)
NATIVE_X_RENDERER_HOOK(8229AD10, DrawVerticesUP)
NATIVE_X_RENDERER_HOOK(8229A850, BeginVertices)

// Render targets, clears, resolves, tiling. Clear (sub_822AE460) has another signature in this XDK
// (dev, flags, D3DCOLOR, Z, stencil: no rects) and only unpacks the color for ClearF: ClearF alone is hooked.
NATIVE_X_RENDERER_HOOK(8229A048, SetRenderTarget)
NATIVE_X_RENDERER_HOOK(8229A3D8, SetDepthStencilSurface)
NATIVE_X_RENDERER_HOOK(822AE4C8, ClearF)
NATIVE_X_RENDERER_HOOK(822A1560, Resolve)
// BeginTiling takes (dev, count, rects, ...) in this XDK, with no flags argument: NativeXRenderer reads
// (dev, flags, count, rects), so the arguments are shifted for it while it looks and restored for the game.
REX_EXTERN(__imp__sub_822AE778);
REX_HOOK_RAW(sub_822AE778) {
  if (!::native_x_renderer::detail::g_hooks_active) [[likely]] {
    __imp__sub_822AE778(ctx, base);
    return;
  }
  const uint64_t r4 = ctx.r4.u64, r5 = ctx.r5.u64, r6 = ctx.r6.u64;
  ctx.r6.u64 = r5;
  ctx.r5.u64 = r4;
  ctx.r4.u64 = 0;
  ::native_x_renderer::detail::Enter(::native_x_renderer::Call::kBeginTiling, ctx, base);
  ctx.r4.u64 = r4;
  ctx.r5.u64 = r5;
  ctx.r6.u64 = r6;
  __imp__sub_822AE778(ctx, base);
  ::native_x_renderer::detail::Leave(::native_x_renderer::Call::kBeginTiling, ctx, base);
}
NATIVE_X_RENDERER_HOOK(822AEAD0, EndTiling)
NATIVE_X_RENDERER_HOOK(822AE608, SetPredication)
NATIVE_X_RENDERER_HOOK(82299E18, SetViewport)  // the integer form; the float setter is sub_822977B0
NATIVE_X_RENDERER_HOOK(82299D20, SetScissorRect)

// Shaders, vertex input, textures, constants.
NATIVE_X_RENDERER_HOOK(822905F8, SetVertexShader)
NATIVE_X_RENDERER_HOOK(82290250, SetPixelShader)
NATIVE_X_RENDERER_HOOK(822907C8, SetVertexDeclaration)
NATIVE_X_RENDERER_HOOK(82299E98, SetStreamSource)
NATIVE_X_RENDERER_HOOK(82299FB8, SetIndices)
NATIVE_X_RENDERER_HOOK(8229E100, SetTexture)
NATIVE_X_RENDERER_HOOK(8228FDB8, SetVertexShaderConstantF)
NATIVE_X_RENDERER_HOOK(8228FE90, SetPixelShaderConstantF)

// Resources: the engine calls the common unlock (sub_822966B8) directly for its buffers (LTCG), which flushes
// through FlushCpuRange; TextureUnlock is the typed thunk.
NATIVE_X_RENDERER_HOOK(8229DC48, TextureUnlock)
NATIVE_X_RENDERER_HOOK(822AF8C8, FlushCpuRange)

// Command buffer and frame. No occlusion queries were found in this executable.
NATIVE_X_RENDERER_HOOK(822A3BB0, KickSegment)
NATIVE_X_RENDERER_HOOK(822A2D78, NewSegment)
NATIVE_X_RENDERER_HOOK(82290988, SetShaderGPRAllocation)
NATIVE_X_RENDERER_HOOK(822A9088, Swap)
NATIVE_X_RENDERER_HOOK(822A95C0, Present)

// Command buffers: the engine records its meshes (sub_82850F90 begins, sub_828519B0 ends) and runs them every frame
// (sub_82850F70, sub_8285C540); RunCommandBuffer writes the INDIRECT_BUFFER.
// Z pass: BeginZPass sets the Z pass flag (+11068 |= 0x40), clears depth and stencil under predication 1 and 2;
// EndZPass lets the GPU run the recorded draws again for color.
NATIVE_X_RENDERER_HOOK(822AEF88, BeginZPass)
NATIVE_X_RENDERER_HOOK(822AF218, EndZPass)
NATIVE_X_RENDERER_HOOK(822A6BC8, BeginCommandBuffer)
NATIVE_X_RENDERER_HOOK(822A6FB8, EndCommandBuffer)
NATIVE_X_RENDERER_HOOK(822A73D8, RunCommandBuffer)

namespace ssarecomp {

const native_x_renderer::Profile& NativeXRendererProfile() {
  static const native_x_renderer::Profile profile = [] {
    native_x_renderer::Profile p;
    p.game = "Skylanders: Spyro's Adventure";
    p.xdk_version = "2.0.20500";
    p.output_width = 1280;
    p.output_height = 720;
    // src/hooks/ultrawide_hook.cpp widens the cameras to the window's aspect (ultrawide_fov): the renderer may fill a
    // wider output instead of drawing the 16:9 picture between bars (native_x_renderer_fill_screen).
    p.widens_cameras = true;
    // HUD off (D169): the draw that puts the finished scene (1120x704 at 0x18f30000-ish, after the bloom) into the
    // 1280x720 output; the HUD, dialogs and menus come after it into the same target.
    static const uint64_t kSceneComposite[] = {0x75E7AC77A1795570ull};
    p.scene_composite_pixel_shaders = kSceneComposite;
    p.scene_composite_pixel_shader_count = uint32_t(std::size(kSceneComposite));
    // DLSS / FSR 3.1 (D170): the main 3D view is the 1120x704 scene (the game keeps that size with the native
    // renderer, hooks/scene_size_hook.cpp). It ends at the scene's first copy for the effects after it (water,
    // particles, bloom): every resolve goes through sub_82147A88 (returning to 0x82147AEC); the scene's copy is
    // the one from sub_8292AF10's call (returning to 0x8292AF10 one level up), first after the opaque pass.
    p.view_width = 1120;
    p.view_height = 704;
    p.upscale_resolve_caller = 0x82147AEC;
    p.upscale_resolve_outer_caller = 0x8292AF10;
    native_x_renderer::DeviceLayout& d = p.device;
    // The draw's flush (DrawIndexedVertices 0x8229B170): VS constants +0, PS constants +8, the register groups and
    // the program +16, fetch slots (low half, slot 0 in bit 31: SetTexture's 1 << 63 >> (sampler + 32)) and the
    // 0x2280 group +24, the 0x2300/0x2380 groups and bool/loop constants +32, tile-dependent +40.
    d.vs_constants_dirty = 0;
    d.ps_constants_dirty = 8;
    d.fetch_constants_dirty = 24;
    d.fetch_dirty_slot0_bit = 31;
    d.command_buffer_write = 48;
    d.fetch_constants = 1152;
    d.vs_float_constants = 1920;
    d.ps_float_constants = 6016;
    d.bool_loop_constants = 10112;
    d.register_groups = {{
        {10368, 0x2000, 16},
        {10444, 0x2100, 21},
        {10528, 0x2180, 5},
        {10548, 0x2200, 12},
        {10596, 0x2280, 21},
        {10680, 0x2300, 38},
        {10832, 0x2380, 8},
    }};
    d.fence_counter = 11036;
    d.write_back_block = 11024;
    d.flags = 11068;
    d.vertex_declaration = 12680;  // SetVertexDeclaration 0x822907D8
    d.index_buffer = 12684;        // SetIndices 0x8229A03C; DrawIndexedVertices reads it
    d.render_targets = 12688;      // SetRenderTarget: addi r11,r4,3172
    d.depth_stencil = 12704;       // SetDepthStencilSurface 0x8229A3F0
    d.vertex_buffers = 12708;      // SetStreamSource: addi r11,r29,3177
    d.textures = 12792;            // SetTexture: addi r11,r4,3198
    d.viewport = 12896;            // the float viewport setter 0x82297930
    d.pixel_shader = 12940;        // SetPixelShader 0x822902D4
    d.vertex_shader = 12944;       // SetVertexShader 0x82290698
    d.predication_mask = 12956;    // SetPredication 0x822AE708
    d.tile_count = 12996;          // BeginTiling 0x822AE794
    d.tile_rects = 13000;          // BeginTiling 0x822AE7BC-0x822AE7FC
    d.inline_draw_end = 13716;     // BeginVertices 0x8229ACF8; DrawVerticesUP 0x8229AD48
    native_x_renderer::ObjectLayout& o = p.objects;
    o.texture_fetch = 28;  // SetTexture reads texture+28...+48
    o.surface_info = 24;
    o.surface_color_depth_info = 28;  // SetRenderTarget 0x8229A080
    o.surface_size = 36;              // ClearF 0x822AE4F4
    o.surface_width_minus_one = {18, 14};
    o.surface_height_minus_one = {3, 15};
    o.buffer_address = 24;
    o.buffer_size = 28;
    return p;
  }();
  return profile;
}

}  // namespace ssarecomp
