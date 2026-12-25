/* cflags: @divpad -ffast-math */
#include "common.h"

typedef struct {
    u8 pad0[0x63];
    u8 f63;
    u8 f64;
    u8 f65;
    u8 f66;
    u8 pad67[0x29];
    union {
        s32 word;
        u8 byte[4];
    } f90[2];
    u8 pad98[0x58];
    s16 fF0;
    s16 fF2;
    s16 fF4;
    s16 fF6;
    f32 fF8;
    s16 fFC;
    s16 fFE;
} Type1;

typedef struct {
    u8 pad0[0x48];
    void (*f48)(f32, f32, s32);
} Type2;

extern Type1 D_004CD750__pal;
extern Type1 D_004CE86C;
Type1 *D_002203B4__pal = &D_004CD750__pal;
f32 D_002203C8[2] = {0.5f, 0.25f};
f32 D_002203D0[2] = {2.0f, 1.0f};
s32 D_002203D8 = 3;
s32 D_002203DC = 4;
extern s32 D_0021DE40;
extern s32 D_002231DC;
extern s32 D_002231E0;
extern s32 D_002231E4;
extern s32 D_002231E8;
extern s32 D_002231EC;
extern f32 D_002231F0;
extern f32 D_002231F4;
extern f32 D_002231F8;
extern s32 D_002231FC;
extern u8 D_00223200__pal;
extern u8 D_00223201;
extern u8 D_00223202;
extern u8 D_00223203;
extern s32 D_00223208__pal[2];
extern f32 D_00223214__pal;
extern f32 D_00223218[1];
extern Type2 *func_0046DCE8(s32, s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00475F88(s32, s32, f32);

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}
static __inline__ f32 larger(f32 a, f32 b) {
    return b > a ? b : a;
}

/* A color channel at most 255. */
static __inline__ s32 capped(s32 value) {
    return value < 256 ? value : 255;
}

/* Runs the lightning of a sky: picks the time and the strength of the next flash, plays its thunder, lets the flash rise and fade, and brightens the colors of the sky with it. */
void func_L00_0068E6D0(void) {
    s32 color[4];
    f32 strength, part;
    s32 near, limit, level;
    s32 i, j;
    Type2 *sound;

    if (D_002203B4__pal->fF2 != 0 && D_002231E8 < D_0021DE40) {
        D_002231E8 = D_0021DE40;
        if (D_002231DC < D_0021DE40 || D_002231E0 < D_0021DE40) {
            if (D_002231E0 < D_0021DE40) {
                strength = func_00472EB8(0.7f, 1.0f);
                D_00223218[0] = strength;
                limit = D_002203B4__pal == &D_004CE86C ? D_002203DC : D_002203D8;
                if (func_00472EB8(0.0f, 1.0f) < D_002203B4__pal->fF8 && D_002231FC < limit) {
                    D_002231E0 = D_0021DE40 + func_00472E70(D_002203B4__pal->fFC, D_002203B4__pal->fFE);
                    D_002231FC++;
                } else {
                    D_002231E0 = D_0021DE40 + func_00472E70(D_002203B4__pal->fF4, D_002203B4__pal->fF6);
                    D_002231FC = 0;
                }
                near = 1;
            } else {
                strength = func_00472EB8(0.3f, 0.5f);
                near = 0;
                D_00223218[0] = strength;
                D_002231DC = D_0021DE40 + func_00472E70(D_002203B4__pal->fF0, D_002203B4__pal->fF2);
            }
            if (D_002231EC == 1) {
                D_002231F4 = smaller(D_002231F4 + strength * 0.5f, 1.0f);
                D_002231F8 = larger(D_002231F8 * 0.75f, 0.75f);
            } else if (D_002231EC == -1) {
                D_002231EC = 1;
                if (D_002231F0 < strength) {
                    D_002231F4 = smaller(strength + D_002231F0 * 0.5f, 1.0f);
                    D_002231F8 = func_00472EB8(0.75f, 1.25f);
                } else {
                    D_002231F4 = smaller(D_002231F0 + strength * 0.5f, 1.0f);
                    D_002231F8 = larger(D_002231F8 * 0.75f, 0.75f);
                }
            } else {
                D_002231EC = 1;
                D_002231F4 = strength;
                D_002231F8 = func_00472EB8(0.75f, 1.25f);
            }
            sound = func_0046DCE8(0x2022, 0x50);
            if (sound != NULL) {
                sound->f48(strength, D_002231F8, near);
            }
        } else if (D_002231E4 < D_0021DE40) {
            f32 volume, pitch;

            volume = func_00472EB8(0.2f, 0.5f);
            pitch = func_00472EB8(0.75f, 1.25f);
            D_002231E4 = D_0021DE40 + func_00472E70(D_002203B4__pal->fF0, D_002203B4__pal->fF2);
            sound = func_0046DCE8(0x2022, 0x50);
            if (sound != NULL) {
                sound->f48(volume, pitch, 0);
            }
        }
        if (D_002231EC == 1) {
            D_002231F0 += D_002231F4 * (D_002231F8 * 0.13078438f);
            if (D_002231F0 >= D_002231F4) {
                D_002231F0 = D_002231F4;
                D_002231EC = -1;
            }
        } else if (D_002231EC == -1) {
            D_002231F0 -= larger(D_002231F0 * (D_002231F8 * 0.052982014f), -0.012f);
            if (D_002231F0 <= 0.0f) {
                D_002231F0 = 0.0f;
                D_002231EC = 0;
            }
        }
    }
    if (D_002231EC != 0 && D_002231F0 > 0.5f) {
        f32 *gains;
        f32 scale = 1.5f;

        if (D_002203B4__pal == &D_004CE86C) {
            scale = 2.0f;
        }
        part = (D_002231F0 - 0.5f) * 2.0f * D_00223214__pal;
        level = func_00475F88(D_002203B4__pal->f63, D_002203B4__pal->f63 * scale, part);
        D_00223200__pal = capped(level);
        level = func_00475F88(D_002203B4__pal->f64, D_002203B4__pal->f64 * scale, part);
        D_00223201 = capped(level);
        level = func_00475F88(D_002203B4__pal->f65, D_002203B4__pal->f65 * scale, part);
        D_00223202 = capped(level);
        if (D_002203B4__pal == &D_004CE86C) {
            if (part < 0.25f) {
                D_00223203 = D_002203B4__pal->f66;
            } else {
                f32 rest = 0.75f;

                part = (part - 0.25f) / rest;
                D_00223203 = func_00475F88(D_002203B4__pal->f66, 255, part * (part * part * part));
            }
            gains = D_002203D0;
        } else {
            D_00223203 = D_002203B4__pal->f66;
            gains = D_002203C8;
        }
        for (i = 0; i < 2; i++) {
            s32 *words = (s32 *)D_002203B4__pal->f90;
            u8 *bytes = (u8 *)((u32)words + (i << 2));

            part = (D_002231F0 - 0.5f) * 2.0f * gains[i] + 1.0f;
            color[3] = bytes[3];
            color[2] = bytes[2];
            color[1] = bytes[1];
            color[0] = bytes[0];
            for (j = 0; j < 4; j++) {
                color[j] = capped(color[j] * part);
            }
            D_00223208__pal[i] = (color[3] << 24) | (color[2] << 16) | (color[1] << 8) | color[0];
        }
    } else {
        D_00223200__pal = D_002203B4__pal->f63;
        D_00223201 = D_002203B4__pal->f64;
        D_00223202 = D_002203B4__pal->f65;
        D_00223203 = D_002203B4__pal->f66;
        D_00223208__pal[0] = D_002203B4__pal->f90[0].word;
        D_00223208__pal[1] = D_002203B4__pal->f90[1].word;
    }
}
