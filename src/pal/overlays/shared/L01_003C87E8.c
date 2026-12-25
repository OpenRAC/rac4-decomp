/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct { u8 bytes[0x20]; } Instance;
typedef struct { u8 bytes[0x30]; vu0_q position; u8 pad40[0]; } Geometry;

extern s32 D_0021DE3C;
extern s32 current_level;
extern s16 **D_L01_0021E904;
extern s32 D_L01_0021E908;
extern s32 draw_callbacks;
extern f32 D_L00_002223C8;
extern f32 D_002213EC;
extern Instance *D_00221E48;
extern Geometry *D_L00_00222EE0;
extern u8 D_L00_0022CAC0[];
extern void func_00449A28(void *, void (*)(u8 *), u8 *);
extern f32 math_sin(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_004543B8(f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_0046C6B0(u8 *);
extern s32 func_00472DF8(void *, s32, s32);
extern s32 func_L01_0059C740(vu0_q);
extern void func_L01_003C8EA8(u8 *);
extern void func_L01_00634690(void *, s32, s32, s32);

/* The dot product of two vectors' xyz. */
static __inline__ f32 dot_xyz(const vu0_q *a, const vu0_q *b, vu0_q *saved) {
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(*a, *b), vu0_ones(), &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Colour cycle of a level object's light group: pulses the group's instances
 * between two colours, or sweeps the change along a direction. */
void func_L01_003C87E8(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0xAC);

    if (current_level == 7 && !func_L01_0059C740(*(vu0_q *)(obj + 0x10))) return;
    if (*(s32 *)(p + 0x80)) return;
    if (*(s32 *)(p + 0x84) && D_0021DE3C) return;
    if (obj[0x20] && (D_002213EC > 0.98f || D_L00_002223C8 > 0.98f) && current_level != 8) return;
    switch (obj[0x20]) {
    case 0: {
        f32 radians, speed;
        if (*(s32 *)p >= D_L01_0021E908 || !D_L01_0021E904[*(s32 *)p] || *(s32 *)p == -1) {
            func_0046C6B0(obj);
            return;
        }
        radians = 0.017453292f;
        *(f32 *)(p + 8) = func_004543B8(*(f32 *)(p + 8) * radians);
        speed = *(f32 *)(p + 4) * radians;
        *(f32 *)(p + 4) = speed * 0.020000001f;
        *(s32 *)(p + 0x14) = (p[0x22] << 16) | (p[0x21] << 8) | p[0x20];
        *(s32 *)(p + 0x18) = (p[0x25] << 16) | (p[0x24] << 8) | p[0x23];
        if (*(s32 *)(p + 0x68)) obj[0x30] = p[0x68];
        else obj[0x30] = 255;
        if (*(s32 *)(p + 0x1C)) {
            if (*(f32 *)(p + 0x7C) == 0.0f) obj[0x20] = 1;
            else obj[0x20] = 2;
            return;
        }
        *(s32 *)(p + 0x30) = (p[0x29] << 24) | (p[0x28] << 16) | (p[0x27] << 8) | p[0x26];
        *(s32 *)(p + 0x34) = (p[0x2D] << 24) | (p[0x2C] << 16) | (p[0x2B] << 8) | p[0x2A];
        if (*(f32 *)(p + 0x40) == 0.0f && *(f32 *)(p + 0x44) == 0.0f && *(f32 *)(p + 0x48) == 0.0f) {
            *(s32 *)(p + 0x6C) = 1;
        }
        func_00449A28(&draw_callbacks, func_L01_003C8EA8, obj);
        obj[0x20] = 3;
        return;
    }
    case 1: {
        s16 *item;
        s32 old, red, green, blue;
        Instance *target;
        f32 phase;
        if (*(s32 *)(p + 0x64) != -1 && !func_00472DF8(D_L00_0022CAC0, *(s32 *)(p + 0x64), 0)) break;
        phase = func_00454328(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        *(f32 *)(p + 0xC) = phase;
        old = *(s32 *)(p + 0x10);
        if (*(f32 *)(p + 8) != 0.0f) {
            s32 selected = *(s32 *)(p + 0x14);
            if (phase > *(f32 *)(p + 8)) selected = *(s32 *)(p + 0x18);
            *(s32 *)(p + 0x10) = func_00454480(old, selected, 0.120000005f);
        } else {
            *(s32 *)(p + 0x10) = func_00454480(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), math_sin(phase) * 0.5f + 0.5f);
        }
        if (*(s32 *)(p + 0x10) != old) {
            red = *(s32 *)(p + 0x10) & 255;
            green = (*(s32 *)(p + 0x10) >> 8) & 255;
            blue = (*(s32 *)(p + 0x10) >> 16) & 255;
            for (item = D_L01_0021E904[*(s32 *)p]; item; item++) {
                if (item[-1] < 0 && item != D_L01_0021E904[*(s32 *)p]) break;
                target = &D_00221E48[*item & 0x7FFF];
                if (!target) break;
                func_L01_00634690(target, red, green, blue);
            }
        }
        return;
    }
    case 2: {
        vu0_q saved[2];
        vu0_q direction[1];
        vu0_q facing, unit;
        s16 *item;
        Instance *target;
        Geometry *source;
        u16 index;
        f32 angle, value;

        if (*(s32 *)(p + 0x64) != -1 && !func_00472DF8(D_L00_0022CAC0, *(s32 *)(p + 0x64), 0)) break;
        facing = *(vu0_q *)(p + 0x70);
        unit = vu0_resize_in(facing, 1.0f / vu0_read_w(facing), saved);
        value = *(f32 *)(p + 0xC);
        direction[0] = unit;
        *(f32 *)(p + 0xC) = func_00454328(value, *(f32 *)(p + 4));
        item = D_L01_0021E904[*(s32 *)p];
        for (;;) {
            goto test_item;
        next_item:
            index = *item;
            source = &D_L00_00222EE0[index & 0x7FFF];
            if (!source) return;
            angle = func_004543B8(*(f32 *)(p + 0xC) - dot_xyz(&source->position, direction, saved) * 6.2831855f);
            if (*(f32 *)(p + 8) != 0.0f) {
                value = angle - *(f32 *)(p + 8) + 1.0f;
                if (angle > 2.1415927f) value = 3.1415927f - angle;
                value = value < 1.0f ? value : 1.0f;
                value = value > 0.0f ? value : 0.0f;
                *(s32 *)(p + 0x10) = func_00454480(*(s32 *)(p + 0x18), *(s32 *)(p + 0x14), value);
            } else {
                *(s32 *)(p + 0x10) = func_00454480(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), math_sin(angle) * 0.5f + 0.5f);
            }
            func_L01_00634690(target, p[0x10], p[0x11], p[0x12]);
            item++;
        test_item:
            if (!item) return;
            if (item[-1] < 0 && item != D_L01_0021E904[*(s32 *)p]) return;
            index = *item;
            target = &D_00221E48[index & 0x7FFF];
            if (!target) return;
            goto next_item;
        }
    }
    case 3:
        if (*(s32 *)(p + 0x64) != -1 && !func_00472DF8(D_L00_0022CAC0, *(s32 *)(p + 0x64), 0)) break;
        func_00449A28(&draw_callbacks, func_L01_003C8EA8, obj);
        return;
    }
}
