#version 410 core
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// The chip's texture function, fog and alpha test, per pixel, in the chip's
// units (colour bytes 0..255, 0x80 = 1.0 when modulating; alpha 0x80 opaque).
// Blending and the depth test are GL's fixed-function state.

in vec3 v_stq;
in vec4 v_colour;
in float v_colour_w;
in float v_fog;
#ifdef OPENRAC_EFFECT_MATERIAL
#define OPENRAC_EFFECT_WORLD 1
in vec3 v_world;
#endif

uniform sampler2D tex_T0;
#ifdef OPENRAC_EFFECT_PAIR
// Effect quads that take turns with two textures are one draw: v_pair picks the second one.
flat in float v_pair;
uniform sampler2D tex_T2;
#elif defined(OPENRAC_EFFECT_DST_BLEND)
// Snapshot of the target (Cd, Ad) before a DestinationAlpha blend GL cannot express (e.g. ALPHA 0x51).
uniform sampler2D tex_T2;
uniform int dst_blend_mode;  // A | (B << 2) | (D << 4) | (full_range_alpha << 6)
#endif
#ifndef OPENRAC_EFFECT_FIXED
uniform sampler2D tex_T1;      // with distance_field: R the glyphs' opacity, A the distance to their edge
#endif
uniform int textured;
uniform int tcc;              // take alpha from the texture
uniform int tfx;              // 0 modulate, 1 decal, 2 highlight, 3 highlight2
uniform float tex_alpha_scale;  // 1: texture alpha in the chip's units; 0.5: 0..255
uniform int frame_alpha_on;     // 1: the frame read takes the world's game alpha, at least 0x80
uniform int world_alpha_live;   // with frame_alpha_on: tex_world_alpha holds the world's game alpha
uniform sampler2D tex_world_alpha;  // the frame as the world left it, its alpha the game's, unit 6
uniform int clut_remap;       // the texture is a target read as PSMT8H: its alpha indexes tex_clut
uniform sampler2D tex_clut;   // with clut_remap: the CLUT, 256 x 1, alpha in the chip's units
uniform int fog_enable;
uniform vec3 fog_colour;      // 0..255
uniform int alpha_test;       // 0 off, else TEST.ATST (2 LESS ... 7 NOTEQUAL)
uniform float alpha_ref;      // TEST.AREF
uniform int alpha_keep_failing;  // the second pass of the double draw
uniform int distance_field;   // the texture's alpha is a distance field (text drawn sharp)
uniform int sharp_scale;      // a picture scaled up: cubic (Catmull-Rom) instead of bilinear
uniform int source_scale;     // the blend's weight of Cs, applied here (GlBlend): 1 As, 2 FIX; 3, 4 the weight itself; 5 As, cut
uniform float source_fix;     // FIX / 128, unclamped
uniform sampler2D tex_depth;  // source_scale 7: the world's depth (reversed window depth), unit 3
uniform vec2 depth_nf;        // source_scale 7: the world projection's near and far planes (game units)
uniform sampler2D depth_clut; // source_scale 7, 8: the CLUT the game rebuilt the frame's alpha through, unit 5
uniform int depth_clut_live;  // 1: depth_clut holds it; 0: the retail Big Sleep curve below

layout(location = 0) out vec4 out_colour;

// Deadlocked's depth alpha (retail, GS dump of The Big Sleep): the game copies its Z buffer into the
// frame (Z16 view, 8-pixel columns), reads it back as PSMT8H through a CLUT into the frame's alpha,
// and its glow sprites then add Cs * Ad. So the frame's alpha, per pixel, is a function of the GS Z24
// of the surface there: z < 0x10000 gives CLUT[z >> 8] (127 at z 0 down to 0), z >= 0x10000 gives
// (z >> 8) & 255 (0 at 0x10000 up to 255). The GS Z is a + b / d for the view depth d in game units
// (renderer/world/world_frame.cpp game_projection).
const float kDepthAlphaClut[256] = float[256](
    127.0, 127.0, 126.0, 125.0, 124.0, 123.0, 122.0, 121.0, 120.0, 120.0, 119.0, 118.0, 117.0, 116.0, 115.0, 114.0,
    114.0, 113.0, 112.0, 111.0, 110.0, 109.0, 108.0, 108.0, 107.0, 106.0, 105.0, 104.0, 104.0, 103.0, 102.0, 101.0,
    100.0, 100.0, 99.0, 98.0, 97.0, 96.0, 96.0, 95.0, 94.0, 93.0, 92.0, 92.0, 91.0, 90.0, 89.0, 89.0,
    88.0, 87.0, 86.0, 86.0, 85.0, 84.0, 83.0, 83.0, 82.0, 81.0, 81.0, 80.0, 79.0, 78.0, 78.0, 77.0,
    76.0, 76.0, 75.0, 74.0, 74.0, 73.0, 72.0, 72.0, 71.0, 70.0, 69.0, 69.0, 68.0, 68.0, 67.0, 66.0,
    66.0, 65.0, 64.0, 64.0, 63.0, 62.0, 62.0, 61.0, 60.0, 60.0, 59.0, 59.0, 58.0, 57.0, 57.0, 56.0,
    56.0, 55.0, 54.0, 54.0, 53.0, 53.0, 52.0, 51.0, 51.0, 50.0, 50.0, 49.0, 49.0, 48.0, 47.0, 47.0,
    46.0, 46.0, 45.0, 45.0, 44.0, 44.0, 43.0, 43.0, 42.0, 42.0, 41.0, 41.0, 40.0, 40.0, 39.0, 39.0,
    38.0, 38.0, 37.0, 37.0, 36.0, 36.0, 35.0, 35.0, 34.0, 34.0, 33.0, 33.0, 32.0, 32.0, 31.0, 31.0,
    30.0, 30.0, 30.0, 29.0, 29.0, 28.0, 28.0, 27.0, 27.0, 27.0, 26.0, 26.0, 25.0, 25.0, 24.0, 24.0,
    24.0, 23.0, 23.0, 22.0, 22.0, 22.0, 21.0, 21.0, 21.0, 20.0, 20.0, 19.0, 19.0, 19.0, 18.0, 18.0,
    18.0, 17.0, 17.0, 17.0, 16.0, 16.0, 16.0, 15.0, 15.0, 15.0, 14.0, 14.0, 14.0, 13.0, 13.0, 13.0,
    13.0, 12.0, 12.0, 12.0, 11.0, 11.0, 11.0, 11.0, 10.0, 10.0, 10.0, 9.0, 9.0, 9.0, 9.0, 8.0,
    8.0, 8.0, 8.0, 7.0, 7.0, 7.0, 7.0, 7.0, 6.0, 6.0, 6.0, 6.0, 5.0, 5.0, 5.0, 5.0,
    5.0, 4.0, 4.0, 4.0, 4.0, 4.0, 3.0, 3.0, 3.0, 3.0, 3.0, 3.0, 2.0, 2.0, 2.0, 2.0,
    2.0, 2.0, 2.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0
);

float depth_alpha_from_world(bool glow) {
    ivec2 pixel = clamp(ivec2(gl_FragCoord.xy), ivec2(0), textureSize(tex_depth, 0) - 1);
    float depth = texelFetch(tex_depth, pixel, 0).r;
    float n = depth_nf.x;
    float f = depth_nf.y;
    // Reversed window depth n (f - d) / (d (f - n)) solved for the view depth d; no surface (0) is the far plane.
    float d = (n * f) / (depth * (f - n) + n);
    float z = clamp(-688.161408 + 524277.505 / max(d, 0.001), 0.0, 16777215.0);
    float index = floor(z / 256.0);
    // The glow sprites sit at Z 0xFFFF with ZTST GEQUAL: nearer pixels (z >= 0x10000) fail the depth
    // test and get no glow at all; the rest weigh Cs by the CLUT.
    // Anything else reads the rebuilt alpha itself: nearer pixels hold the Z's middle byte.
    float curve = depth_clut_live != 0 ? floor(texelFetch(depth_clut, ivec2(int(min(index, 255.0)), 0), 0).a * 255.0 + 0.5)
                                       : kDepthAlphaClut[int(min(index, 255.0))];
    float ad = z < 65536.0 ? curve : (glow ? 0.0 : mod(index, 256.0));
    return ad / 128.0;
}


#ifndef OPENRAC_EFFECT_FIXED
bool alpha_passes(float a) {
    float value = floor(a + 0.5);
    switch (alpha_test) {
        case 2: return value < alpha_ref;
        case 3: return value <= alpha_ref;
        case 4: return value == alpha_ref;
        case 5: return value >= alpha_ref;
        case 6: return value > alpha_ref;
        case 7: return value != alpha_ref;
        default: return true;
    }
}

#endif

#ifdef OPENRAC_UPSCALED_TEXTURE_COLOURS
// OPENRAC_UPSCALED_TEXTURE_COLOURS_SOURCE
#endif

// A picture drawn larger than it is: Catmull-Rom through five bilinear taps, which keeps edges and
// small text crisp where bilinear blurs them. Where it is not larger (a texel is at least a pixel),
// the plain sample.
vec4 sample_scaled_picture(vec2 uv) {
    vec2 size = vec2(textureSize(tex_T0, 0));
    vec2 texel = uv * size;
    if (max(length(dFdx(texel)), length(dFdy(texel))) >= 1.0) {
        return texture(tex_T0, uv);
    }
    vec2 centre = floor(texel - 0.5) + 0.5;
    vec2 f = texel - centre;
    vec2 w0 = f * (-0.5 + f * (1.0 - 0.5 * f));
    vec2 w1 = 1.0 + f * f * (-2.5 + 1.5 * f);
    vec2 w2 = f * (0.5 + f * (2.0 - 1.5 * f));
    vec2 w3 = f * f * (-0.5 + 0.5 * f);
    vec2 w12 = w1 + w2;
    vec2 near = (centre + w2 / w12) / size;
    vec2 before = (centre - 1.0) / size;
    vec2 after = (centre + 2.0) / size;
    vec4 sum = texture(tex_T0, vec2(near.x, before.y)) * (w12.x * w0.y)
             + texture(tex_T0, vec2(before.x, near.y)) * (w0.x * w12.y)
             + texture(tex_T0, near) * (w12.x * w12.y)
             + texture(tex_T0, vec2(after.x, near.y)) * (w3.x * w12.y)
             + texture(tex_T0, vec2(near.x, after.y)) * (w12.x * w3.y);
    float weight = w12.x * w0.y + w0.x * w12.y + w12.x * w12.y + w3.x * w12.y + w12.x * w3.y;
    return clamp(sum / weight, 0.0, 1.0);
}

void main() {
    vec4 c = v_colour / v_colour_w;
    // Active volumetric transport replaces the strip's authored fog.
    bool apply_fog = fog_enable != 0;
#ifdef OPENRAC_EFFECT_ATMOSPHERE
    apply_fog = apply_fog && atmosphere_enabled == 0;
#endif
#ifdef OPENRAC_EFFECT_FOG
    bool gs_colour = apply_fog && textured != 0 && tfx == 0;
#endif
#ifndef OPENRAC_EFFECT_FIXED
    if (textured != 0)
#endif
    {
        // S/Q, T/Q per pixel, as the chip divides.
#if defined(OPENRAC_EFFECT_PAIR)
        // v_pair is flat, the same over a whole triangle, so the derivatives stay valid.
        vec4 t = (v_pair > 0.5 ? texture(tex_T2, v_stq.xy / v_stq.z)
                               : sample_upscaled_texture_colours(v_stq.xy / v_stq.z))
                 * 255.0;
#elif defined(OPENRAC_UPSCALED_TEXTURE_COLOURS)
        vec4 t = sample_upscaled_texture_colours(v_stq.xy / v_stq.z) * 255.0;
#else
        vec4 t = (sharp_scale != 0 ? sample_scaled_picture(v_stq.xy / v_stq.z)
                                   : texture(tex_T0, v_stq.xy / v_stq.z))
                 * 255.0;
#endif
#ifndef OPENRAC_EFFECT_FIXED
        if (distance_field != 0) {
            // The edge from the distance field, about a pixel wide at any size; inside it, the
            // glyph's own opacity (the font fades its glyphs downwards), in the chip's units.
            vec4 f = texture(tex_T1, v_stq.xy / v_stq.z);
            float w = max(fwidth(f.a) * 0.75, 1e-4);
            t.a = smoothstep(0.5 - w, 0.5 + w, f.a) * f.r * 128.0;
        } else
#endif
        {
            // The frame read into the bloom (frame_alpha_on) takes the game alpha the native world
            // wrote (mesh.frag frame_alpha_game: a byte, 0xFF on emissive texels, kept aside in
            // tex_world_alpha) and 0x80, what the chip's opaque surfaces write, where it wrote less.
            t.a = frame_alpha_on == 0 ? t.a * tex_alpha_scale
                  : world_alpha_live != 0
                      ? max(128.0, texture(tex_world_alpha, v_stq.xy / v_stq.z).a * 255.0)
                      : 128.0;
            // PSMT8H: the chip reads each pixel's top byte (its alpha) as an index into the CLUT.
            if (clut_remap != 0) {
                int index = int(clamp(floor(t.a + 0.5), 0.0, 255.0));
                t = texelFetch(tex_clut, ivec2(index, 0), 0) * 255.0;
            }
        }
        // Byte RGB products are bounded by 255*255=65025 (<65504); alpha remains FP32.
        if (tfx == 0) {
#ifdef OPENRAC_EFFECT_FOG
            if (gs_colour) {
                // Keep the GS's byte truncation between sampling, modulation and fog.
                // Allow a small tolerance for sampler precision at integer texel values.
                c.rgb = trunc(trunc(c.rgb) * trunc(t.rgb + 0.05) / 128.0);
            } else
#endif
            {
                c.rgb = vec3(mp_vec3(c.rgb) * mp_vec3(t.rgb) / mp_float(128));
            }
            // The chip's alpha is whole: (Av * At) >> 7. Faint smoke and glows came out about 1.8x
            // too bright without the cut.
            c.a = tcc != 0 ? floor(floor(c.a + 0.01) * floor(t.a + 0.05) / 128.0) : c.a;
        } else if (tfx == 1) {
            c.rgb = t.rgb;
            c.a = tcc != 0 ? t.a : c.a;
        } else if (tfx == 2) {
            c.rgb = vec3(mp_vec3(c.rgb) * mp_vec3(t.rgb) / mp_float(128) + mp_float(c.a));
            c.a = tcc != 0 ? c.a + t.a : c.a;
        } else {
            c.rgb = vec3(mp_vec3(c.rgb) * mp_vec3(t.rgb) / mp_float(128) + mp_float(c.a));
            c.a = tcc != 0 ? t.a : c.a;
        }
    }
    // COLCLAMP: the chip clamps to 0..255.
    c = clamp(c, 0.0, 255.0);
    if (apply_fog) {
#ifdef OPENRAC_EFFECT_FOG
        if (gs_colour) {
            // v_fog normalises the byte to 255, while the GS uses a divisor of 256.
            c.rgb = trunc(mix(fog_colour, c.rgb, v_fog * (255.0 / 256.0)));
        } else
#endif
        {
            c.rgb = vec3(mix(mp_vec3(fog_colour), mp_vec3(c.rgb), mp_float(v_fog)));
        }
    }
#ifndef OPENRAC_EFFECT_FIXED
    // A pixel that fails the test writes nothing.
    bool failed = alpha_test != 0 && alpha_passes(c.a) == (alpha_keep_failing != 0);
#ifdef OPENRAC_SAMPLE_MASK
    // On a multisampled frame its samples are masked out: with discard there, Intel Arc's driver
    // lost whole draws (menu text).
    gl_SampleMask[0] = failed ? 0 : -1;
#else
    // Elsewhere it is discarded and gl_SampleMask is never written: on one sample a pixel, Adreno
    // drew a flickering checkerboard over the menus' panels when it was.
    if (failed) {
        discard;
    }
#endif
#endif
    // Alpha 0x80 is 1.0 for blending.
#ifdef OPENRAC_EFFECT_MATERIAL
    c.rgb = effect_material(c.rgb / 255.0) * 255.0;
#endif
#ifdef OPENRAC_EFFECT_COMPOSITE
    if (effect_has_composite()) {
        vec3 medium_transmittance = vec3(1), medium_scatter = vec3(0);
#ifdef OPENRAC_EFFECT_ATMOSPHERE
        medium_transmittance = atmosphere_apply(vec3(1), v_world, false);
        medium_scatter = atmosphere_apply(vec3(0), v_world, atmosphere_inscatter != 0);
#endif
        out_colour = effect_composite(medium_transmittance, medium_scatter);
        return;
    }
#endif
#ifdef OPENRAC_EFFECT_ATMOSPHERE
    c.rgb = atmosphere_apply(c.rgb / 255.0, v_world, atmosphere_inscatter != 0) * 255.0;
#endif
    // Weights above 1 (As or FIX up to 0xFF) that GL's blend factors would clamp.
    // The chip cuts the weighted colour to a whole number too: (Cs * As) >> 7.
#ifdef OPENRAC_EFFECT_DST_BLEND
    {
        ivec2 pixel = clamp(ivec2(gl_FragCoord.xy), ivec2(0), textureSize(tex_T2, 0) - 1);
        vec4 dst = texelFetch(tex_T2, pixel, 0);
        vec3 cd = floor(dst.rgb * 255.0 + 0.5);
        float ad = (dst_blend_mode & 64) != 0 ? floor(dst.a * 255.0 + 0.5) / 128.0 : dst.a;
        int a_sel = dst_blend_mode & 3;
        int b_sel = (dst_blend_mode >> 2) & 3;
        int d_sel = (dst_blend_mode >> 4) & 3;
        vec3 term_a = a_sel == 0 ? c.rgb : (a_sel == 1 ? cd : vec3(0.0));
        vec3 term_b = b_sel == 0 ? c.rgb : (b_sel == 1 ? cd : vec3(0.0));
        vec3 term_d = d_sel == 0 ? c.rgb : (d_sel == 1 ? cd : vec3(0.0));
        c.rgb = clamp(trunc((term_a - term_b) * ad) + term_d, 0.0, 255.0);
        out_colour = vec4(c.rgb / 255.0, c.a / 128.0);
        return;
    }
#endif
    if (source_scale == 1) {
        c.rgb = min(floor(c.rgb * floor(c.a + 0.01) / 128.0 + 0.001), 255.0);
    } else if (source_scale == 2) {
        c.rgb = min(floor(c.rgb * source_fix + 0.001), 255.0);
    } else if (source_scale == 3) {
        c.rgb = vec3(min(c.a / 128.0, 1.0) * 255.0);  // Cd (As + 1): As as the colour, DST_COLOR
    } else if (source_scale == 4) {
        c.rgb = vec3(min(source_fix, 1.0) * 255.0);  // Cd (FIX + 1)
    } else if (source_scale == 5) {
        // (Cs - Cd) As + Cd, GL adding Cd (1 - As): the chip cuts (Cs - Cd) As down to a whole
        // number, so Cs As goes in a hair under half a step low and GL's rounding cuts too.
        c.rgb = max(c.rgb * min(c.a, 128.0) / 128.0 - 0.498, 0.0);
    } else if (source_scale == 7) {
        // Cs * Ad with the depth alpha, (Cs * Ad) >> 7, for a glow over the frame's depth.
        c.rgb = min(floor(c.rgb * depth_alpha_from_world(true)), 255.0);
    } else if (source_scale == 8) {
        // (Cs - Cd) Ad + Cd: Cs with Ad as its alpha for GL's SRC_ALPHA lerp (Ad above 1 stops at 1).
        out_colour = vec4(c.rgb / 255.0, min(depth_alpha_from_world(false), 1.0));
        return;
    } else if (source_scale == 6) {
        // Full-range destination alpha (0..255 stored in 0..1) for a following shader-blended
        // DestinationAlpha strip (e.g. ALPHA 0x51), so Ad > 0x80 is not clamped by RGBA8.
        out_colour = vec4(c.rgb / 255.0, c.a / 255.0);
        return;
    }
    out_colour = vec4(c.rgb / 255.0, c.a / 128.0);
}
