/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 hit;
    u8 pad2D[0x43];
    f32 size;
    u8 pad74[0x4C];
    vu0_q dir;
} Moby;

typedef struct Slot {
    u8 pad0[0x3C];
    Moby *owner;
} Slot;

extern Slot hit_records[];
extern s32 current_level;
extern s32 current_mission;
extern s32 D_00222C20[2];
extern f32 D_00222C8C;

extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern f32 rand_range_pal(f32, f32);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void shard_burst_spawn(Moby *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, s32, f32, s32, s32, s32);
extern void effect_spawn_particle_burst(vu0_q, vu0_q, s32, f32, f32, f32, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void breakable_drop_bolts(Moby *);
extern void moby_spawn_copy(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);

/* A breakable pipe: waits to be hit, then bursts from both ends into pieces, smoke and sparks along its axis and removes
 * itself. point is read before it is set, as on the disc, and so is dir where nothing is drawn. */
void breakable_pipe_update(Moby *moby)
{
    vu0_q point;
    s32 kind;
    s32 color;
    vu0_q dir;
    vu0_q drift;
    vu0_q away;
    u8 *hit;

    if (current_level == 1 || current_level == 0x15) {
        if (current_mission == 8 || current_mission == 0x10 || current_mission == 0x19) return;
    }
    switch (moby->state) {
    case 0:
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
        if (D_00222C8C < 0.9f) {
            dir = moby->dir;
            dir = vu0_scale_xyz(dir, vu0_float_x(rand_range_pal(4.0f, 6.0f) * 0.020000001f));
            drift = dir;
            point = moby_local_to_world(moby, point, moby->size * 8.0f, moby->size * 8.0f, 0.0f);
            drift = vu0_scale_xyz(drift, vu0_const_x(0x3F400000));
            {
                /* FAKEMATCH: a puff of smoke at point. A nested function, only so that point lives on the stack; the result of `moby_local_to_world` goes straight into it. */
                __inline__ void smoke(Moby *owner, vu0_q way) {
                    shard_burst_spawn(owner, point, owner->size * 3.0f, 4, 1, way, 3.0f, owner->size * 4.0f, owner->size * 6.0f, 0x50404040, 0, 0xB4);
                }

                smoke(moby, drift);
                away = dir;
                explosion_spawn(point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->size * 3.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                              0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0, dir);
                effect_spawn_spark_burst(D_00222C20, point, dir, 0x1E, 0.7f, rand_range_pal(3.0f, 6.0f) * 0.020000001f, 0xA, 0.0f, 0x64, 0x50A0A0, 0);
                away = vu0_scale_xyz(away, vu0_const_x(0x3E800000));
                effect_spawn_particle_burst(point, away, 10, 0.008f, 1.0f, 1.03f, 0x80808080, 0);

                point = moby_local_to_world(moby, point, moby->size * 8.0f, moby->size * -8.0f, 0.0f);
                smoke(moby, drift);
                explosion_spawn(point, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->size * 3.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800,
                              0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0, 0, 0, dir);
                effect_spawn_spark_burst(D_00222C20, point, dir, 0x1E, 0.7f, rand_range_pal(3.0f, 6.0f) * 0.020000001f, 0xA, 0.0f, 0x64, 0x50A0A0, 0);
                effect_spawn_particle_burst(point, away, 10, 0.008f, 1.0f, 1.03f, 0x80808080, 0);
                moby_break_into_pieces(moby, kind, dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            }
        } else {
            moby_break_into_pieces(moby, kind, dir, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x245F, 0);
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
        break;
    }
}
