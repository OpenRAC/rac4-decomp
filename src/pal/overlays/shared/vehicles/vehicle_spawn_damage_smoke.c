/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
extern s32 level_game_time_pal[];
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_drifting_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);

static __inline__ void add_z(vu0_q *v, vu0_q d) {
    *v = vu0_add_z(*v, d);
}

static __inline__ void clear(vu0_q *v) { *v = 0; }
static __inline__ void copy(vu0_q *d, vu0_q *s) { *d = *s; }

/* Spawns a puff of smoke from a damaged vehicle. */
void vehicle_spawn_damage_smoke(u8 *vehicle, u8 *moby) {
    vu0_q pos;
    vu0_q velocity;
    u8 *particle;
    u8 *data;
    f32 size;

    if (moby[0x67] == 9 && *(s32 *)(vehicle + 0x2C8) - 100 >= level_game_time_pal[0]) {
        copy(&pos, (vu0_q *)(moby + 0x10));
        clear(&velocity);
        add_z(&pos, vu0_const_x(0x3F400000));
        {
            f32 r = rand_range_pal(0.0f, 1.25f) + 0.25f;
            add_z(&velocity, vu0_float_x(r * 0.020000001f));
        }
        particle = particle_spawn_drifting_smoke(0.0f, 1.0f, 1.01f, 210000.0f, &pos, 1, &velocity, 0x101010, 0);
        if (particle != 0) {
            particle[3] = 0x44;
            *(s16 *)(particle + 0xA) = (rand_int_pal(0x3C, 0xA0) * 5 + 2) / 6;
            particle[9] = 100;
            data = particle + 0x20;
            size = (rand_int_pal(1, 10) * 5 + 2) / 6;
            *(vu0_q *)(particle + 0x30) = vu0_set_w(*(vu0_q *)(particle + 0x30), vu0_w_float(size));
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            data[0xB] = particle[0xA];
        }
    }
}
