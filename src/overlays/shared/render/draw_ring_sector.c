/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s64 texture_cache_get_tex0(s32, s32);
extern f32 angle_add(f32, f32);
extern void gs_textured_quad_draw(s64 *corners, s32 *uvs, s32 *colors, s64 texture, s32 clamp);

typedef struct {
    f32 x, y, z, w;
} Direction;

/* Draws a ring sector as 16 textured quads between two radii around a centre in GS coordinates. The arc is turned by a
   quarter and each quad goes on by (end - start) / divisions. */
void draw_ring_sector(s32 centerX, s32 centerY, s32 radiusA, s32 radiusB, s32 *colors, s32 *uvs, s32 image,
                       s32 divisions, f32 start, f32 end) {
    s64 depth;
    s64 corners[4];
    Direction dir, next;
    s64 texture;
    f32 step, angle, nextAngle;
    f32 pair[2];
    s32 vf15;
    s32 i = 15;

    texture = texture_cache_get_tex0(image, 1);
    depth = 0xFFFFF000000000;
    step = (end - start) / (f32)divisions;
    angle = angle_add(start, 1.5707964f);
    nextAngle = angle_add(angle, step);
    for (; i >= 0; i--) {
        vu0_sin_cos(angle, pair, vf15);
        dir.x = pair[1];
        dir.y = pair[0];
        dir.z = 0.0f;
        vu0_sin_cos(nextAngle, pair, vf15);
        next.x = pair[1];
        next.y = pair[0];
        next.z = 0.0f;
        corners[0] = ((s64)(s32)(dir.x * (f32)radiusA) + centerX) + (((s64)(s32)(dir.y * (f32)radiusA) + centerY) << 16) + depth;
        corners[1] = ((s64)(s32)(dir.x * (f32)radiusB) + centerX) + (((s64)(s32)(dir.y * (f32)radiusB) + centerY) << 16) + depth;
        corners[2] = ((s64)(s32)(next.x * (f32)radiusA) + centerX) + (((s64)(s32)(next.y * (f32)radiusA) + centerY) << 16) + depth;
        corners[3] = ((s64)(s32)(next.x * (f32)radiusB) + centerX) + (((s64)(s32)(next.y * (f32)radiusB) + centerY) << 16) + depth;
        gs_textured_quad_draw(corners, uvs, colors, texture, 1);
        angle = nextAngle;
        nextAngle = angle_add(angle, step);
    }
}
