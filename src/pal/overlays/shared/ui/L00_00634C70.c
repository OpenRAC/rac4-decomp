#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    u8 pad18[0x34 - 0x18];
    u16 f34;
    u8 pad36[0xBC - 0x36];
    s16 fBC;
    u8 padBE[0xC0 - 0xBE];
    vu0_q fC0;
    u8 padD0[0xF8 - 0xD0];
    f32 fF8;
} Moby634;

typedef struct {
    s16 f0;
    s32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    Moby634 *f14;
    s16 f18;
} Entry634;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x170 - 0x1C];
} Slot634;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[3];
} TypeInfo634;

typedef struct {
    u8 pad0[0x634];
    Moby634 *f634;
} Player634;

extern s32 func_L00_00634BF8(Moby634 *);
extern void *local_hero_get(s32 arg0);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);

extern s32 *hero_count_ptr;
extern s32 is_multiplayer;
extern u8 D_0021DEB9;
extern Entry634 D_0030E360[];
extern Slot634 D_0030EA80[];
extern TypeInfo634 D_004B2A98[];

// Fills moby's D_0030E360 entry (slot from func_L00_00634BF8): type, arg2, counter +2 capped at 30, 0x10/0x14 floats, f10 from type flag 8.
void func_L00_00634C70(Moby634 *moby, s32 type, s32 arg2) {
    s32 idx;
    s32 i;
    Moby634 *m;

    idx = func_L00_00634BF8(moby);
    if (idx < 0) {
        return;
    }
    if (type == 0) {
        for (i = 0; i < *hero_count_ptr; i++) {
            if (((Player634 *)local_hero_get(i))->f634 == moby) {
                D_0030EA80[i].f18 = idx;
            }
        }
        if (is_multiplayer != 1) {
            arg2 = 2;
        }
    }
    if (type == 3 && moby->fBC != 0x268B) {
        type = 0x11;
    }
    D_0030E360[idx].f0 = type;
    D_0030E360[idx].f4 = arg2;
    D_0030E360[idx].f18 += 2;
    D_0030E360[idx].f18 = D_0030E360[idx].f18 > 30 ? 30 : D_0030E360[idx].f18;
    D_0030E360[idx].f8 = D_0030E360[idx].f14->f10;
    D_0030E360[idx].fC = D_0030E360[idx].f14->f14;
    if ((D_0030E360[idx].f0 + D_004B2A98)->fC & 8) {
        m = D_0030E360[idx].f14;
        if (m->f34 & 0x100) {
            D_0030E360[idx].f10 = func_00454208(vec_x(m->fC0), vec_y(m->fC0));
        } else {
            D_0030E360[idx].f10 = m->fF8;
        }
        if (D_0021DEB9 != 0) {
            D_0030E360[idx].f10 = -D_0030E360[idx].f10;
            D_0030E360[idx].f10 = func_00454328(D_0030E360[idx].f10, 1.5707964f);
        } else {
            D_0030E360[idx].f10 = func_00454370(D_0030E360[idx].f10, 1.5707964f);
        }
    } else {
        D_0030E360[idx].f10 = 0.0f;
    }
}
