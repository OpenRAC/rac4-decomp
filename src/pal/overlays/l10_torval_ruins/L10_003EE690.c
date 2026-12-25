/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 hit_index;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x38];
    s16 *vars;
    u8 padB0[0x30];
    vu0_q basis_z;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

typedef struct {
    u8 pad0[0x2C];
    f32 damage;
} Hit;

typedef struct {
    f32 x, y, z;
} Point;

extern Record D_0023F180[];
extern f32 D_0022280C;
extern s32 D_002227D0[2];
extern Point D_0039D540[4];
extern Hit *moby_damage_get(Moby *, s32, s32);
extern s32 func_00472E70(s32, s32);
extern s32 timer_tick_short(s16 *);
extern void func_00474368(Moby *, s32, s32);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern vu0_q func_L01_005A32E0(void *, vu0_q, f32, f32, f32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0047BFE0(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void func_L00_005F32B0(Moby *);
extern void sound_stop_by_index(s32, Moby *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_0046C6B0(Moby *);
extern void func_L10_003EEC90(Moby *);

/* Runs a barrel that is set off by a hit: it waits, burns down while hits shorten its time, and then blows up.
 * position is read before it is set, as on the disc: the lq $a1 in front of func_L01_005A32E0. */
void func_L10_003EE690(Moby *moby) {
    s16 *fuse = moby->vars;
    Hit *hit;

    switch (moby->state) {
    case 0:
        *fuse = func_00472E70(0x46, 0x5A);
        moby->hit_index = 0xFF;
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (moby->hit_index == 0xFF || (&D_0023F180[0] + moby->hit_index)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_004E2EF0(0, 4, moby);
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        timer_tick_short(fuse);
        if (*fuse <= 0 || D_0022280C > 0.9f) {
            func_00474368(moby, 3, -1);
        }
        if (moby->hit_index == 0xFF || (&D_0023F180[0] + moby->hit_index)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            *fuse -= (s32)(hit->damage * 2.0f);
            moby->hit_index = 0xFF;
        }
        func_L10_003EEC90(moby);
        break;
    case 3: {
        vu0_q position;
        vu0_q direction;
        s32 source;
        s32 shift;

        func_0046CAB8(moby, &source, &shift);
        position = func_L01_005A32E0(moby, position, moby->scale * D_0039D540[1].x, moby->scale * D_0039D540[1].y,
                                      moby->scale * D_0039D540[1].z);
        {
            /* FAKEMATCH: where position is. A nested function, only so that position lives on the stack and the call above writes straight into it. */
            __inline__ vu0_q place(void) {
                return position;
            }

            explosion_spawn(place(), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 5.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0,
                          0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0,
                          0, 0, *(vu0_q *)D_002227D0);
            direction = vu0_resize_at(&moby->basis_z, 0.120000005f);
            func_0047BFE0(moby, source, direction, 1, 0x23, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
            func_L00_005F32B0(moby);
            sound_stop_by_index(0, moby);
            func_004E2EF0(1, 0, moby);
            func_0046C6B0(moby);
        }
        break;
    }
    }
}
