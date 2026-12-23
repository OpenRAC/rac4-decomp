/* Not matching yet: SIZE ours 1672 / disc 1656 (tools/try_func.py func_L01_003C8668 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct { u8 bytes[0x20]; } Instance;
typedef struct { u8 bytes[0x30]; vu0_q position; u8 pad40[0]; } Geometry;

extern s32 D_0021DDB4;
extern s32 D_0021DE10;
extern s16 **D_0021E884;
extern s32 D_0021E888;
extern s32 D_00222A9C;
extern f32 D_00222B88;
extern f32 D_00222B8C;
extern Instance *D_00223688;
extern Geometry *D_00223690;
extern u8 D_002301C0[];
extern void func_004493E8(void *, void (*)(u8 *), u8 *);
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453BA0(f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0046BDD0(u8 *);
extern s32 func_00472518(void *, s32, s32);
extern s32 func_L01_00598418(vu0_q);
extern void func_L01_003C8D28(u8 *);
extern void func_L01_0062F6A8(void *, s32, s32, s32);

static __inline__ void resize_to(vu0_q *result, vu0_q v, f32 length) {
    *result = vu0_resize(v, length);
}

/* The w lane of a vector as a float. */
static __inline__ f32 vu0_read_w(vu0_q v) {
    vu0_q x;
    __asm__("vaddw.x %0, $vf0, %1w" : "=j"(x) : "j"(v));
    return vu0_read_x(x);
}

/* The dot product of two vectors' xyz. */
static __inline__ f32 dot_xyz(const vu0_q *a, const vu0_q *b) {
    vu0_q product, sum, weight;
    vu0_q saved[2];
    weight = vu0_ones();
    product = vu0_mul(*a, *b);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Colour cycle of a level object's light group: pulses the group's instances
 * between two colours, or sweeps the change along a direction. */
void func_L01_003C8668(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0xAC);
    vu0_q direction;

    if (D_0021DE10 == 7 && !func_L01_00598418(*(vu0_q *)(obj + 0x10))) return;
    if (*(s32 *)(p + 0x80)) return;
    if (*(s32 *)(p + 0x84) && D_0021DDB4) return;
    if (obj[0x20] && (D_00222B8C > 0.98f || D_00222B88 > 0.98f) && D_0021DE10 != 8) return;
    switch (obj[0x20]) {
    case 0: {
        f32 radians, speed;
        if (*(s32 *)p >= D_0021E888 || !D_0021E884[*(s32 *)p] || *(s32 *)p == -1) {
            func_0046BDD0(obj);
            return;
        }
        radians = 0.017453292f;
        *(f32 *)(p + 8) = func_00453BA0(*(f32 *)(p + 8) * radians);
        speed = *(f32 *)(p + 4) * radians;
        *(f32 *)(p + 4) = speed * 0.016666668f;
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
        func_004493E8(&D_00222A9C, func_L01_003C8D28, obj);
        obj[0x20] = 3;
        return;
    }
    case 1: {
        s16 *item;
        s32 old, red, green, blue;
        Instance *target;
        f32 phase;
        if (*(s32 *)(p + 0x64) != -1 && !func_00472518(D_002301C0, *(s32 *)(p + 0x64), 0)) break;
        phase = func_00453B10(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        *(f32 *)(p + 0xC) = phase;
        old = *(s32 *)(p + 0x10);
        if (*(f32 *)(p + 8) != 0.0f) {
            s32 selected = *(s32 *)(p + 0x14);
            if (phase > *(f32 *)(p + 8)) selected = *(s32 *)(p + 0x18);
            *(s32 *)(p + 0x10) = func_00453C68(old, selected, 0.1f);
        } else {
            *(s32 *)(p + 0x10) = func_00453C68(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), func_00453940(phase) * 0.5f + 0.5f);
        }
        if (*(s32 *)(p + 0x10) != old) {
            red = *(s32 *)(p + 0x10) & 255;
            green = (*(s32 *)(p + 0x10) >> 8) & 255;
            blue = (*(s32 *)(p + 0x10) >> 16) & 255;
            for (item = D_0021E884[*(s32 *)p]; item; item++) {
                if (item[-1] < 0 && item != D_0021E884[*(s32 *)p]) break;
                target = &D_00223688[*item & 0x7FFF];
                if (!target) break;
                func_L01_0062F6A8(target, red, green, blue);
            }
        }
        return;
    }
    case 2: {
        s16 *item;
        Instance *target;
        Geometry *source;
        u16 index;
        f32 angle, blend;
        if (*(s32 *)(p + 0x64) != -1 && !func_00472518(D_002301C0, *(s32 *)(p + 0x64), 0)) break;
        {
            vu0_q facing = *(vu0_q *)(p + 0x70);
            resize_to(&direction, facing, 1.0f / vu0_read_w(facing));
        }
        *(f32 *)(p + 0xC) = func_00453B10(*(f32 *)(p + 0xC), *(f32 *)(p + 4));
        item = D_0021E884[*(s32 *)p];
        for (;;) {
            goto test_item;
        next_item:
            index = *item;
            source = &D_00223690[index & 0x7FFF];
            if (!source) return;
            angle = func_00453BA0(*(f32 *)(p + 0xC) - dot_xyz(&source->position, &direction) * 6.2831855f);
            if (*(f32 *)(p + 8) != 0.0f) {
                blend = angle - *(f32 *)(p + 8) + 1.0f;
                if (angle > 2.1415927f) blend = 3.1415927f - angle;
                blend = blend < 1.0f ? blend : 1.0f;
                blend = blend > 0.0f ? blend : 0.0f;
                *(s32 *)(p + 0x10) = func_00453C68(*(s32 *)(p + 0x18), *(s32 *)(p + 0x14), blend);
            } else {
                *(s32 *)(p + 0x10) = func_00453C68(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), func_00453940(angle) * 0.5f + 0.5f);
            }
            func_L01_0062F6A8(target, p[0x10], p[0x11], p[0x12]);
            item++;
        test_item:
            if (!item) return;
            if (item[-1] < 0 && item != D_0021E884[*(s32 *)p]) return;
            index = *item;
            target = &D_00223688[index & 0x7FFF];
            if (!target) return;
            goto next_item;
        }
    }
    case 3:
        if (*(s32 *)(p + 0x64) != -1 && !func_00472518(D_002301C0, *(s32 *)(p + 0x64), 0)) break;
        func_004493E8(&D_00222A9C, func_L01_003C8D28, obj);
        return;
    }
}
