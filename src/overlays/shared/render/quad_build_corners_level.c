#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

extern f32 math_cos(f32);
extern f32 math_sin(f32);

/* Builds the four corners of a quad from two opposite corners, optionally rotated by `angle` and
   scaled into 1/16 pixel units. A positive `inset` shrinks it toward its center and a negative
   one grows it. */
void quad_build_corners_level(Vec2 a, Vec2 b, f32 *corners, f32 scale_x, f32 scale_y, f32 inset, f32 angle, s32 scaled) {
    Vec2 half;
    Vec2 center;
    Vec2 r0;
    Vec2 r1;
    f32 cos_angle;
    f32 sin_angle;

    if (angle == 0.0f) {
        if (scaled) {
            corners[0] = a.x * scale_x * 16.0f;
            corners[1] = a.y * scale_y * 16.0f;
            corners[6] = b.x * scale_x * 16.0f;
            corners[7] = b.y * scale_y * 16.0f;
        } else {
            corners[0] = a.x;
            corners[1] = a.y;
            corners[6] = b.x;
            corners[7] = b.y;
        }
        half.x = (corners[6] - corners[0]) * 0.5f;
        half.y = (corners[7] - corners[1]) * 0.5f;
        corners[2] = corners[6];
        corners[3] = corners[1];
        corners[4] = corners[0];
        corners[5] = corners[7];
        if (inset > 0.0f) {
            half.x *= inset;
            half.y *= inset;
            corners[0] += half.x;
            corners[1] += half.y;
            corners[6] -= half.x;
            corners[7] -= half.y;
            corners[2] += half.x;
            corners[3] -= half.y;
            corners[4] -= half.x;
            corners[5] += half.y;
        } else if (inset < 0.0f) {
            inset = -inset;
            half.x *= inset;
            half.y *= inset;
            corners[2] -= half.x;
            corners[3] += half.y;
            corners[4] += half.x;
            corners[5] -= half.y;
            corners[0] -= half.x;
            corners[1] -= half.y;
            corners[6] += half.x;
            corners[7] += half.y;
        }
        return;
    }

    cos_angle = math_cos(angle);
    sin_angle = math_sin(angle);
    if (scaled) {
        half.x = (b.x - a.x) * 16.0f;
        half.y = (b.y - a.y) * 16.0f;
        center.x = (a.x * 16.0f + half.x * 0.5f) * scale_x;
        center.y = (a.y * 16.0f + half.y * 0.5f) * scale_y;
        r0.x = scale_x * 0.5f * cos_angle;
        r0.y = scale_x * 0.5f * sin_angle;
        r1.x = scale_y * -0.5f * sin_angle;
        r1.y = scale_y * 0.5f * cos_angle;
    } else {
        half.x = b.x - a.x;
        half.y = b.y - a.y;
        center.x = a.x + half.x * 0.5f;
        center.y = a.y + half.y * 0.5f;
        r0.x = cos_angle * 0.5f;
        r0.y = sin_angle * 0.5f;
        r1.x = sin_angle * -0.5f;
        r1.y = cos_angle * 0.5f;
    }
    corners[0] = half.x * -r0.x + half.y * -r1.x + center.x;
    corners[1] = half.x * -r0.y + half.y * -r1.y + center.y;
    corners[2] = half.x * r0.x + half.y * -r1.x + center.x;
    corners[3] = half.x * r0.y + half.y * -r1.y + center.y;
    corners[4] = half.x * -r0.x + half.y * r1.x + center.x;
    corners[5] = half.x * -r0.y + half.y * r1.y + center.y;
    corners[6] = half.x * r0.x + half.y * r1.x + center.x;
    corners[7] = half.x * r0.y + half.y * r1.y + center.y;
    if (inset > 0.0f) {
        half.x = (corners[6] - corners[0]) * 0.5f * inset;
        half.y = (corners[7] - corners[1]) * 0.5f * inset;
        corners[0] += half.x;
        corners[1] += half.y;
        corners[6] -= half.x;
        corners[7] -= half.y;
        half.x = (corners[4] - corners[2]) * 0.5f * inset;
        half.y = (corners[5] - corners[3]) * 0.5f * inset;
        corners[2] += half.x;
        corners[3] -= half.y;
        corners[4] -= half.x;
        corners[5] += half.y;
    } else if (inset < 0.0f) {
        inset = -inset;
        half.x = (corners[4] - corners[2]) * 0.5f * inset;
        half.y = (corners[5] - corners[3]) * 0.5f * inset;
        corners[2] -= half.x;
        corners[3] += half.y;
        corners[4] += half.x;
        corners[5] -= half.y;
        half.x = (corners[6] - corners[0]) * 0.5f * inset;
        half.y = (corners[7] - corners[1]) * 0.5f * inset;
        corners[0] -= half.x;
        corners[1] -= half.y;
        corners[6] += half.x;
        corners[7] += half.y;
    }
}
