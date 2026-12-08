#include "common.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct Condition {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14[4];
    f32 f24[4];
    s16 f34;
    s16 f36;
    s32 f38;
    u8 f3C[4];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 f44;
    s32 f48;
    f32 f4C;
} Condition;

extern s32 func_0047C378(Quadword position, s32 index);
extern s32 func_L01_0056D850(s32 arg0);
extern s32 func_L01_0056D9B0(s32 arg0);
extern void func_L01_0056DFC0(s32 idx, s32 *above, s32 *below, s32 *total, f32 thresh);
extern s32 func_00472818(void *p);
extern f32 func_L01_005A9CA0(void *object);
extern f32 func_L01_00570B30(void *object);
extern s32 func_L01_0056D740(void *arg0);

extern u8 *D_00222E14;
extern u8 *D_00222CF4;
extern s32 D_00222E60;
extern u16 *D_0028C0E0[];
extern u8 *D_003660F8[10];

/* Return 1 when every condition set in c holds (for player when one is given), else 0. */
s32 func_L01_0056C038(Condition *c, void *player)
{
    s32 above;
    s32 below;
    s32 total;
    u8 r;
    s32 found;
    s32 i;
    u16 *list;
    u8 *object;

    if (c == NULL)
        return 0;
    if (c->f0 != -1) {
        if (c->f4 != -1) {
            if (func_0047C378(*(Quadword *)&D_00222E14[c->f4 * 256 + 0x10], c->f0) != (c->f40 & 1))
                return 0;
        } else {
            if (c->f40 == 0 && func_L01_0056D850(c->f0) != 0)
                return 0;
            if (c->f40 == 1 && func_L01_0056D9B0(c->f0) == 0)
                return 0;
            if (c->f40 == 2 && func_L01_0056D9B0(c->f0) != 0)
                return 0;
            if (c->f40 == 3 && func_L01_0056D850(c->f0) == 0)
                return 0;
        }
    }
    if (c->f38 != -1) {
        u8 *p;
        s32 j;
        s32 hit = 0;
        s32 key = *(s32 *)&D_00222CF4[c->f38 * 32 + 0x10];

        for (j = 0, p = D_003660F8[0]; j < 10; p = D_003660F8[++j]) {
            if (p != NULL && *(s32 *)(p + 0x4A0) == key)
                hit = 1;
        }
        if (!hit)
            return 0;
    }
    if (c->f8 != -1) {
        if (c->f36 == -2) {
            func_L01_0056DFC0(c->f8, &above, &below, &total, 1.0f);
            r = below != 0;
            if (c->f44 == 0)
                r ^= 1;
            if (r)
                return 0;
        }
        if (c->f36 == -1) {
            func_L01_0056DFC0(c->f8, &above, &below, &total, 0.02f);
            r = above == 0;
            if (c->f44 == 0)
                r ^= 1;
            if (r)
                return 0;
        }
        if (c->f36 >= 0) {
            func_L01_0056DFC0(c->f8, &above, &below, &total, 1.0f);
            r = above < c->f36;
            if (c->f44 == 0)
                r ^= 1;
            if (r)
                return 0;
        }
    }
    if (c->fC != -1) {
        s32 state = func_00472818(&D_00222E14[c->fC * 256]);

        if (c->f41 != state)
            return 0;
    }
    if (c->f48 >= 0) {
        f32 value = func_L01_005A9CA0(&D_00222E14[c->f48 * 256]);
        if (value < c->f4C)
            return 0;
        if (value >= 1.0f)
            c->f48 = -2;
    }
    if (c->f10 != -1) {
        list = D_0028C0E0[c->f10];
        found = 0;
        while ((c->f10 & 0xFF) != 0xFF && c->f10 <= D_00222E60 && list != NULL
               && ((s16)list[-1] >= 0 || list == D_0028C0E0[c->f10])) {
            object = &D_00222E14[(*list & 0x7FFF) * 256];
            if (object == NULL)
                break;
            if (func_00472818(object) == 0) {
                found = 1;
                break;
            }
            list++;
        }
        if (c->f42 == found)
            return 0;
    }
    for (i = 0; i < 4; i++) {
        if (c->f14[i] != -1) {
            f32 level = func_L01_00570B30(&D_00222E14[c->f14[i] * 256]);

            if (c->f3C[i] != 0 ? level < c->f24[i] : c->f24[i] <= level)
                return 0;
        }
    }
    if (c->f34 == 0xFF)
        return 1;
    if (player == NULL)
        return 1;
    if (c->f43 == 0 && c->f34 < func_L01_0056D740(player))
        return 0;
    if (c->f43 != 0 && func_L01_0056D740(player) <= c->f34)
        return 0;
    return 1;
}
