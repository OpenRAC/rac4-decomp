/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad[0x5C];
    u8 *kind;
} Effects;

extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, vu0_q *);
extern void moby_set_state(u8 *, s32, s32);
extern void player_mobys_clear_collision(void);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 timer_tick_halfword(u16 *);
extern void moby_delete(void *);
extern f32 angle_add(f32, f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void damage_record_init_level(void *, void *, s32, f32);
extern void exploding_shot_draw_rings(void *);

extern vu0_q D_00222B50;
extern u8 D_00222A98[4];
extern CollContext trace_result;
extern Effects particle_texture_table;
extern u8 *hero_pointers[10];

static __inline__ s32 is_target(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ s32 hits(vu0_q *from, vu0_q *to, u8 *target, vu0_q *result) {
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, 0, target, result);
    return hit;
}

/* Spawns the shot's burst at its position. */
static __inline__ void burst(u8 *moby) {
    explosion_spawn(*(vu0_q *)(moby + 0x10), 0, 0x19, 0xA, 0x14, 0x14, 5, 1,
        0.5f, 0.0f, 0.0f, 2.0f,
        0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
        0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222B50);
    /* FAKEMATCH: sched2 puts the constants of the call in the disc's order only when an insn that leaves no code stands between
     * the call and the jump: add_branch_dependences else counts the call to the end of the block and ties it to every insn. */
    __asm__("" : : : "memory");
}

static __inline__ void burst_hit(u8 *moby) {
    u8 *entry = trace_result.entry;

    /* FAKEMATCH: both arms are the same call. The disc loads the entry's kind and the 0xFE it is compared with, but the branch is
     * gone: jump2 merged two equal arms after reload. */
    if (entry != 0 && entry[0x20] == 0xFE) {
        burst(moby);
    } else {
        burst(moby);
    }
}

/* Moves the shot by its velocity, trails three particles and traces its path; on a hit it bursts
   in an explosion and is deleted, and it is also deleted when its life runs out. */
void exploding_shot_update(u8 *moby) {
    vu0_q result[3];
    vu0_q random;
    vu0_q position;
    vu0_q previous;
    vu0_q scale;
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 i;
    s32 hit;

    scale = vu0_const_x(0x40A00000);
    previous = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(previous, *(vu0_q *)pvars);
    damage_record_init_level(result, *(u8 **)(moby + 0xB8), 0x801, *(f32 *)(pvars + 0x18));
    for (i = 2; i >= 0; i--) {
        u8 *particle;
        s32 life;
        s32 spin;

        vector_random_speed(&random, 0.025000000372529030f, 0.050000000745058060f);
        position = vu0_add_xyz(vu0_scale_xyz(random, scale), *(vu0_q *)(moby + 0x10));
        life = rand_int(0xA, 0x1E);
        spin = rand_int(-1, -3);
        particle = particle_type_61_spawn(&position, &D_00222B50, life, 0x4080FF, spin, 0x7F, 0, 0,
            105000.0f, 210000.0f, 0.0016666667070239782f);
        if (particle != 0) {
            particle[3] = 0x48;
            particle[2] = *particle_texture_table.kind;
        }
    }
    {
        u8 *target = *(u8 **)(moby + 0xB8);
        hit = hits(&previous, (vu0_q *)(moby + 0x10), target, result);
    }
    if (hit) {
        if (is_target(&trace_result)) {
            u8 *entry = trace_result.entry;
            if ((u8)(entry[0x20] ^ 3) == 0)
                moby_set_state(entry, 4, -1);
        }
    }
    player_mobys_clear_collision();
    if (hit) {
        if (trace_result.entry != 0 && *(s16 *)(trace_result.entry + 0xBC) == 0x23F7) {
            s32 n;

            u8 **list = hero_pointers;
            u8 *player = *list;

            for (n = 0; n < 10; n++, player = *++list) {
                if (player != 0 && *(u8 **)(player + 0x2EF0) == trace_result.entry) {
                    *(s16 *)(player + 0x412) = 0x28;
                }
            }
        }
        burst_hit(moby);
        moby_delete(moby);
    } else if (timer_tick_halfword((u16 *)(moby + 0x6A))) {
        moby_delete(moby);
    } else {
        *(f32 *)(pvars + 0x10) = angle_add(*(f32 *)(pvars + 0x10), 0.15707963705062866f);
        *(f32 *)(pvars + 0x14) = angle_add(*(f32 *)(pvars + 0x14), -0.20943953096866608f);
        callback_list_append(&D_00222A98, exploding_shot_draw_rings, moby);
    }
}
