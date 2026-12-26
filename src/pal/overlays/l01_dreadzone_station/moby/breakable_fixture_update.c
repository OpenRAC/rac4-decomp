/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xB];
    u8 hit;
    u8 pad2D[0x43];
    f32 size;
    u8 pad74[0x6C];
    vu0_q dir;
} Moby;

typedef struct Slot {
    u8 pad0[0x3C];
    Moby *owner;
} Slot;

extern Slot hit_records[];
extern s32 D_00222C20[2];
extern s32 D_L00_00222390[2];
extern f32 D_00222C8C;
extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void shard_burst_spawn(Moby *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void moby_spawn_copy(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);

/* Turns a direction round, leaving its w. */
static __inline__ vu0_q reversed(vu0_q v) {
    f32 x = -vec_x(v);
    f32 y = -vec_y(v);
    f32 z = -vec_z(v);

    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, 0.0f)));
}

/* Runs a breakable fixture: waits to be hit, then bursts into pieces, sparks and smoke along its back and removes itself. */
void breakable_fixture_update(Moby *moby) {
    s32 kind;
    s32 color;
    u8 *hit;
    vu0_q away;

    switch (moby->state) {
    case 0:
        moby->hit = 0xFF;
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (moby->hit == 0xFF || (&hit_records[0] + moby->hit)->owner != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        moby_get_bangle_mask(moby, &kind, &color);
        moby_break_into_pieces(moby, kind, *(vu0_q *)D_L00_00222390, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        if (D_00222C8C < 0.9f) {
            shard_burst_spawn(moby, moby->pos, moby->size * 8.0f, 8, 1, *(vu0_q *)D_L00_00222390, 3.0f, moby->size * 20.0f, moby->size * 30.0f, 0x50404040, 0, 0xB4);
            away = vector_limit_length(reversed(moby->dir), 0.14000002f);
            explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->size * 6.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                          0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0, away);
            effect_spawn_spark_burst(D_00222C20, moby->pos, away, 0.7f, 0.120000005f, 0.0f, 0x3C, 0xA, 0x64, 0x50A0A0, 0);
        }
        moby_spawn_copy(moby, 0x2465, 0);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
        break;
    }
}
