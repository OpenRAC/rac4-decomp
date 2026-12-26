/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2C];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
} Moby;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Record;

extern Record damage_queue[];
extern vu0_q zero_vector;

extern u8 *moby_damage_get(Moby *, s32, s32);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void explosion_spawn_with_shards(Moby *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void breakable_drop_bolts(Moby *);
extern void sound_play_moby(s32, s32, Moby *);
extern void moby_delete(Moby *);

/* Once the moby is hit, sets off a blast at each of its two sides and removes it.
 * position[0] is read before it is set, as on the disc: it is an argument of the call that sets it. */
void breakable_twin_blast_update(Moby *moby) {
    u8 *hit;

    if (moby->hit_slot == 0xFF || (damage_queue + moby->hit_slot)->moby != moby) {
        hit = 0;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != 0) {
        vu0_q position[1];
        vu0_q *from = &zero_vector;

        position[0] = moby_local_to_world(moby, position[0], moby->scale * 6.0f, 0.0f, moby->scale * -23.0f);
        explosion_spawn_with_shards(moby, position[0], *from, 0, 0, 0, *from, 8, 3.0f, moby->scale * 1.5f,
                          1.0f, 1.0f, 2.0f);
        position[0] = moby_local_to_world(moby, position[0], -moby->scale * 6.0f, 0.0f, moby->scale * -23.0f);
        explosion_spawn_with_shards(moby, position[0], *from, 0, 0, 0, *from, 8, 3.0f, moby->scale * 1.5f,
                          1.0f, 1.0f, 2.0f);
        breakable_drop_bolts(moby);
        sound_play_moby(0, 0, moby);
        moby_delete(moby);
    }
}
