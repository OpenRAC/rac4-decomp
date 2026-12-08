#include "common.h"

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

extern f32 func_00454140(f32);
extern f32 func_00454158(f32);

void func_L00_0068C2D0(Vec2 a, Vec2 b, f32 *out, f32 sx, f32 sy, f32 inset, f32 angle, s32 scaled) {
    Vec2 half;
    Vec2 center;
    Vec2 r0;
    Vec2 r1;
    f32 c;
    f32 s;

    if (angle == 0.0f) {
        if (scaled) {
            out[0] = a.x * sx * 16.0f;
            out[1] = a.y * sy * 16.0f;
            out[6] = b.x * sx * 16.0f;
            out[7] = b.y * sy * 16.0f;
        } else {
            out[0] = a.x;
            out[1] = a.y;
            out[6] = b.x;
            out[7] = b.y;
        }
        half.x = (out[6] - out[0]) * 0.5f;
        half.y = (out[7] - out[1]) * 0.5f;
        out[2] = out[6];
        out[3] = out[1];
        out[4] = out[0];
        out[5] = out[7];
        if (inset > 0.0f) {
            half.x *= inset;
            half.y *= inset;
            out[0] += half.x;
            out[1] += half.y;
            out[6] -= half.x;
            out[7] -= half.y;
            out[2] += half.x;
            out[3] -= half.y;
            out[4] -= half.x;
            out[5] += half.y;
        } else if (inset < 0.0f) {
            inset = -inset;
            half.x *= inset;
            half.y *= inset;
            out[2] -= half.x;
            out[3] += half.y;
            out[4] += half.x;
            out[5] -= half.y;
            out[0] -= half.x;
            out[1] -= half.y;
            out[6] += half.x;
            out[7] += half.y;
        }
        return;
    }

    c = func_00454140(angle);
    s = func_00454158(angle);
    if (scaled) {
        half.x = (b.x - a.x) * 16.0f;
        half.y = (b.y - a.y) * 16.0f;
        center.x = (a.x * 16.0f + half.x * 0.5f) * sx;
        center.y = (a.y * 16.0f + half.y * 0.5f) * sy;
        r0.x = sx * 0.5f * c;
        r0.y = sx * 0.5f * s;
        r1.x = sy * -0.5f * s;
        r1.y = sy * 0.5f * c;
    } else {
        half.x = b.x - a.x;
        half.y = b.y - a.y;
        center.x = a.x + half.x * 0.5f;
        center.y = a.y + half.y * 0.5f;
        r0.x = c * 0.5f;
        r0.y = s * 0.5f;
        r1.x = s * -0.5f;
        r1.y = c * 0.5f;
    }
    out[0] = half.x * -r0.x + half.y * -r1.x + center.x;
    out[1] = half.x * -r0.y + half.y * -r1.y + center.y;
    out[2] = half.x * r0.x + half.y * -r1.x + center.x;
    out[3] = half.x * r0.y + half.y * -r1.y + center.y;
    out[4] = half.x * -r0.x + half.y * r1.x + center.x;
    out[5] = half.x * -r0.y + half.y * r1.y + center.y;
    out[6] = half.x * r0.x + half.y * r1.x + center.x;
    out[7] = half.x * r0.y + half.y * r1.y + center.y;
    if (inset > 0.0f) {
        half.x = (out[6] - out[0]) * 0.5f * inset;
        half.y = (out[7] - out[1]) * 0.5f * inset;
        out[0] += half.x;
        out[1] += half.y;
        out[6] -= half.x;
        out[7] -= half.y;
        half.x = (out[4] - out[2]) * 0.5f * inset;
        half.y = (out[5] - out[3]) * 0.5f * inset;
        out[2] += half.x;
        out[3] -= half.y;
        out[4] -= half.x;
        out[5] += half.y;
    } else if (inset < 0.0f) {
        inset = -inset;
        half.x = (out[4] - out[2]) * 0.5f * inset;
        half.y = (out[5] - out[3]) * 0.5f * inset;
        out[2] -= half.x;
        out[3] += half.y;
        out[4] += half.x;
        out[5] -= half.y;
        half.x = (out[6] - out[0]) * 0.5f * inset;
        half.y = (out[7] - out[1]) * 0.5f * inset;
        out[0] -= half.x;
        out[1] -= half.y;
        out[6] += half.x;
        out[7] += half.y;
    }
}
