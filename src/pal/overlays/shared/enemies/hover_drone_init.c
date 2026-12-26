/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
} Sub50;

typedef struct {
    u8 pad0[0x18];
    u8 x18;
} Sub200;

typedef struct {
    u8 pad0[0x1A];
    s16 x1A;
    s16 x1C;
    u8 pad1E[0x26];
    f32 x44;
} Sub310;

typedef struct {
    f32 x0;
    s32 x4;
    u8 x8[4];
    u8 pad0C[0x20];
    s16 x2C;
    u8 pad2E[2];
    u8 x30;
    u8 pad31;
    u8 x32;
    u8 pad33[3];
    u8 x36;
    u8 pad37[5];
    u8 x3C;
} Sub280;

typedef struct {
    u8 pad0[4];
    f32 x4;
    s32 x8;
} Sub3F0;

extern u8 hover_drone_anim_sets[];
extern s32 current_level;
extern s32 current_mission;

extern void func_L00_00714A60(u8 *);
extern s32 rand_below_pal(s32);
extern void func_00484A60(u8 *);
extern void moby_motion_set_collision_size(u8 *, f32, f32, f32, f32);
extern void moby_motion_set_speed_params(u8 *, f32, f32, f32, f32, f32, f32, f32);
extern void moby_motion_set_turn_rates(u8 *, f32, f32, f32);
extern void moby_motion_set_anim_sets_pal(u8 *, void *, s32);
extern void func_L01_0056CA60(u8 *);
extern void hover_drone_reset(u8 *);
extern void hover_drone_die(u8 *, s32);

void hover_drone_init(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    Sub50 *s50;
    Sub200 *s200;
    Sub310 *s310;
    Sub280 *s280;
    Sub3F0 *s3F0;
    s32 old;
    s32 cur;
    s32 found;
    s32 i;
    u8 *p;
    u8 *q;
    s32 t;
    u8 *x8;

    func_L00_00714A60(moby);
    if (rand_below_pal(2) != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    *(f32 *)(vars + 0x5FC) = *(f32 *)(moby + 0x70) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_00484A60(moby);
    moby_motion_set_collision_size(moby, *(f32 *)(vars + 0x5FC) * 3.0f, 1.0f, 2.0f, 6.0f);
    moby_motion_set_speed_params(moby, 0.024f, 0.024f, 0.120000005f, 0.6f, 0.120000005f, 0.120000005f, 0.0f);
    moby_motion_set_turn_rates(moby, 0.010053097f, 0.010053097f, 0.50265485f);
    s50 = (Sub50 *)(vars + 0x50);
    s50->x10 = 0.5f;
    s50->x14 = 0.5f;
    *(s32 *)(vars + 0x50) = (*(s32 *)(vars + 0x50) | 0x102) & ~0x40;
    moby_motion_set_anim_sets_pal(moby, hover_drone_anim_sets, 0);
    s310 = (Sub310 *)(vars + 0x310);
    s310->x1C = 3;
    t = vars[0x617];
    s310->x1A = t != 0 ? 1 : 7;
    s310->x44 = *(f32 *)(vars + 0x5FC) * 8.0f;
    s280 = (Sub280 *)(vars + 0x280);
    s280->x2C = 8;
    s280->x30 = 0x14;
    s280->x32 = 0x30;
    s280->x3C = 1;
    s280->x36 = 0;
    old = s280->x4;
    if (*(s16 *)(vars + 0x608) != -1) {
        if (*(s16 *)(vars + 0x60A) == -1) {
            *(s16 *)(vars + 0x60A) = *(s16 *)(vars + 0x608);
        }
        *(s32 *)(vars + 0x284) = *(s16 *)(vars + 0x608) + *(s16 *)(vars + 0x60A);
    } else if (*(s16 *)(vars + 0x60A) != -1) {
        *(s32 *)(vars + 0x284) = *(s16 *)(vars + 0x60A);
    } else {
        if (old < 2) {
            s280->x4 = 100;
        }
        *(s16 *)(vars + 0x608) = *(s32 *)(vars + 0x284) >> 1;
        *(s16 *)(vars + 0x60A) = *(s32 *)(vars + 0x284) - (*(s32 *)(vars + 0x284) >> 1);
    }
    cur = s280->x4;
    found = 0;
    i = 0;
    x8 = s280->x8;
    s200 = (Sub200 *)(vars + 0x200);
    s3F0 = (Sub3F0 *)(vars + 0x3F0);
    q = vars + 0x438;
    p = vars + 0x47C;
    for (; i < 6; i++) {
        if (p[i] == 9) {
            found = 1;
        }
    }
    if (old != cur && found) {
        f32 r = (f32)cur / (f32)old;
        *(s16 *)(moby + 0xB6) = *(u16 *)(moby + 0xB6) * r;
        *(s16 *)(moby + 0xB4) = *(s16 *)(moby + 0xB4) * r;
    }
    s280->x0 = *(s32 *)(vars + 0x284);
    for (i = 0; i < 3; i++) {
        if (x8[i] < 2) {
            x8[i] = 1;
        }
    }
    s200->x18 = 2;
    s3F0->x4 = (*(f32 *)(vars + 0x5FC) * 4.0f) * (*(f32 *)(vars + 0x5FC) * 4.0f);
    s3F0->x8 |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    func_L01_0056CA60(q);
    if (vars[0x458] != 0 && vars[0x459] != 0) {
        hover_drone_reset(moby);
    } else {
        hover_drone_die(moby, 1);
    }
    if (current_level == 1 || current_level == 0x15) {
        if (current_mission == 0x14) {
            *(s16 *)(moby + 0x32) = 0x100;
        }
    }
}
