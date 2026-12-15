#version 410 core
// SPDX-License-Identifier: GPL-3.0-or-later
// Match mesh.vert's position/alpha arithmetic; omit normals, lighting and fog.
invariant gl_Position;
layout(location = 0) in vec3 position;
layout(location = 4) in mat4 model;
#ifndef OPENRAC_DEPTH_RIGID
layout(location = 9) in float palette;
layout(location = 10) in uvec4 joints;
layout(location = 11) in vec4 weights;
#endif
layout(location = 14) in vec4 moby_light;
uniform mat4 view_projection;
uniform float picture_scale;
#ifndef OPENRAC_DEPTH_RIGID
uniform int skinning;
uniform sampler2D palette_texture;
#endif
#ifdef OPENRAC_DEPTH_NORMALS
layout(location = 1) in vec3 normal;
uniform mat4 view;
out vec3 v_surface_normal;
out vec3 v_surface_position;
#endif
#ifndef OPENRAC_DEPTH_SOLID
layout(location = 2) in vec2 uv;
layout(location = 3) in vec4 colour;
layout(location = 8) in vec4 tint;
layout(location = 12) in float light_slot;
layout(location = 13) in float lights;
layout(location = 15) in vec4 moby_ambient;
uniform sampler2D light_texture;
out vec2 v_uv;
out float v_alpha;
flat out int v_glow;
#endif
#ifndef OPENRAC_DEPTH_RIGID
const int kPaletteWidth = 1024;

mat4 joint_matrix(int index) {
    int texel = 4 * index;
    ivec2 at = ivec2(texel % kPaletteWidth, texel / kPaletteWidth);
    return mat4(
        texelFetch(palette_texture, at, 0),
        texelFetch(palette_texture, at + ivec2(1, 0), 0),
        texelFetch(palette_texture, at + ivec2(2, 0), 0),
        texelFetch(palette_texture, at + ivec2(3, 0), 0)
    );
}

#endif

// The ties' layer (LevelScene's colour and depth passes): gl_ClipDistance[2] drops the triangles
// of a vertex TieProc's clipping program cannot project (tie_vertex_off_band).
uniform int tie_guard;

bool tie_vertex_off_band(vec4 clip) {
    // The view context's near plane: 32 integer units, game units x 1024.
    if (clip.w * 1024.0 <= 32.0) {
        return true;
    }
    // GS pixels from the picture's centre (2048, 2048); the picture is picture_scale of the target.
    vec2 pixels = vec2(clip.x / (clip.w * picture_scale) * 320.0, clip.y / clip.w * 224.0);
    return any(greaterThan(abs(pixels), vec2(2048.0)));
}

void main() {
    vec4 p = vec4(position, 1.0);
#ifdef OPENRAC_DEPTH_NORMALS
    vec3 n = normal;
#endif
#ifndef OPENRAC_DEPTH_RIGID
    float total = weights.x + weights.y + weights.z + weights.w;
    if (skinning != 0 && palette >= 0.0 && total > 0.0) {
        int base = int(palette + 0.5);
        mat4 skin = weights.x * joint_matrix(base + int(joints.x))
                    + weights.y * joint_matrix(base + int(joints.y))
                    + weights.z * joint_matrix(base + int(joints.z))
                    + weights.w * joint_matrix(base + int(joints.w));
        p = vec4((skin * p).xyz, 1.0);
#ifdef OPENRAC_DEPTH_NORMALS
        n = mat3(skin) * n;
#endif
    }
#endif
    vec4 world = model * p;
#ifdef OPENRAC_WATER_FLOAT
    mat4 water_pose = water_float_pose(model[3].xyz);
    world = water_pose * world;
#endif
#ifdef OPENRAC_DEPTH_NORMALS
    // Match mesh.vert's smooth normal, including skinning and nonuniform model scale.
    vec3 world_normal = transpose(inverse(mat3(model))) * n;
#ifdef OPENRAC_WATER_FLOAT
    world_normal = mat3(water_pose) * world_normal;
#endif
    v_surface_normal = mat3(view) * world_normal;
    v_surface_position = (view * world).xyz;
#endif
    gl_Position = view_projection * world;
    bool in_picture = moby_light.w > 1.5 && picture_scale < 1.0;
    gl_ClipDistance[0] = in_picture ? picture_scale * gl_Position.w - gl_Position.x : 1.0;
    gl_ClipDistance[1] = in_picture ? picture_scale * gl_Position.w + gl_Position.x : 1.0;
    // A tie vertex VU1's clipping program 224979 cannot put on the GS (before the near plane, or
    // outside the 4096-pixel guard band around the game's 640 x 448 picture): the program drops
    // every triangle that uses it, so a tie the camera is up against shows only its far faces.
    // -1e9 puts the clip plane's crossing next to the triangle's other vertices.
    gl_ClipDistance[2] = tie_guard != 0 && tie_vertex_off_band(gl_Position) ? -1.0e9 : 1.0;
#ifndef OPENRAC_DEPTH_SOLID
    v_uv = uv;
    v_alpha = colour.a * tint.a;
    if (lights >= 0.0 && light_slot >= 0.0) {
        int texel = int(lights + 0.5) + int(light_slot + 0.5);
        v_alpha = texelFetch(light_texture, ivec2(texel % 1024, texel / 1024), 0).a
                  * (255.0 / 128.0) * tint.a;
    }
    if (abs(moby_light.w) > 0.5) {
        v_alpha = colour.a * tint.a;
    }
    v_glow = abs(moby_light.w) > 0.5 && light_slot < -1.5 && moby_ambient.w > 0.5 ? 1 : 0;
    if (v_glow != 0) {
        v_alpha = tint.a;
    }
#endif
}
