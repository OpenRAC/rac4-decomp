/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xB];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern s32 current_level;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 current_mission;
extern f32 D_00222C8C;
extern Record hit_records[];

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_delete_pal(Moby *);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern void breakable_drop_bolts(Moby *);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void moby_spawn_copy(Moby *, s32, s32);

/* Waits until the moby is hit, then throws its parts off along its third axis, makes four blasts around it while the
 * frame time allows, and removes it. In some game modes it goes at once or stays as it is. pos[0] is read before it is
 * set, as on the disc: it is an argument of the call that sets it. */
void breakable_blast_cluster_update(Moby *moby) {
    if (D_0021E8A4 == 0 && coop_campaign_active == 1 && current_mission < 8) {
        moby_delete_pal(moby);
        return;
    }
    if ((current_level == 1 || current_level == 21) && (current_mission == 8 || current_mission == 16 || current_mission == 25)) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->hit_slot = 0xFF;
        func_00474368(moby, 1, -1);
        break;
    case 1: {
        u8 *hit;

        if (moby->hit_slot == 0xFF || (&hit_records[0] + moby->hit_slot)->moby != moby) {
            hit = 0;
        } else {
            hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (hit != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 speed = rand_range_pal(5.0f, 8.0f);
        vu0_q saved[2];
        vu0_q pos[1];
        vu0_q way;
        s32 a;
        s32 b;

        way = vu0_resize_copy_in(moby->fC0, speed * 0.020000001f, saved);
        moby_get_bangle_mask(moby, &a, &b);
        moby_break_into_pieces(moby, a, vu0_scale_xyz(way, vu0_const_x(0x3F266666)), 2.0f, 4.0f, 2.0f, 4.0f, 0xFF, 0xB4, 0, 0, 13.0f, -1.0f, 1.0f, 1.0f,
                      0x23, 0, 3, 0, 0);
        breakable_drop_bolts(moby);
        moby_spawn_copy(moby, 0x2460, 0);
        if (D_00222C8C < 0.9f) {
            pos[0] = moby_local_to_world(moby, pos[0], moby->scale * 3.5f, moby->scale * 3.7f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, rand_range_pal(3.0f, 6.0f) * 0.020000001f, saved);
            explosion_spawn(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->scale * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
            pos[0] = moby_local_to_world(moby, pos[0], moby->scale * 3.5f, moby->scale * 10.0f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, rand_range_pal(3.0f, 6.0f) * 0.020000001f, saved);
            explosion_spawn(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->scale * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
            pos[0] = moby_local_to_world(moby, pos[0], moby->scale * 3.5f, moby->scale * -3.7f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, rand_range_pal(3.0f, 6.0f) * 0.020000001f, saved);
            explosion_spawn(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->scale * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
            pos[0] = moby_local_to_world(moby, pos[0], moby->scale * 3.5f, moby->scale * -10.0f, 0.0f);
            way = vu0_resize_copy_in(moby->fC0, rand_range_pal(3.0f, 6.0f) * 0.020000001f, saved);
            explosion_spawn(pos[0], 0, 25, 20, 20, 20, 45, 0, moby->scale * 0.6f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x80800, 0,
                          0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0x803030, 0x802020, 0, 0, 0, way);
        }
        sound_play_moby_pal(0, 0, moby);
        moby_delete_pal(moby);
        break;
    }
    }
}
