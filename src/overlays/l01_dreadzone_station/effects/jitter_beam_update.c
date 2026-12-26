/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"

#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xE0];
    vu0_q position;
} BeamTarget;

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

extern void vector_random_speed(vu0_q *, f32, f32);
extern void draw_billboard(vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);
extern vu0_q direction_turn_towards(vu0_q, vu0_q, s32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern void moby_set_state(u8 *, s32, s32);
extern void draw_beam_between_points(vu0_q, vu0_q, s32, s32, u32, u32, u32, u32, f32, f32, f32);

extern s32 game_frame_count;
extern CollContext trace_result;
extern vu0_q collision_hit_point;
s32 jitter_beam_last_frame = -1;

/* Whether what was hit is alive and of one of the two classes that the beam wakes up. */
static __inline__ s32 check(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ void put(vu0_q *out, vu0_q value)
{
    *out = value;
}

static __inline__ void read(vu0_q *out, const u8 *at)
{
    *out = *(const vu0_q *)at;
}

/* The way from one point to another. */
static __inline__ vu0_q from_to(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Draws a jittering beam from a moby toward its target and stops it at the first thing it hits. */
void jitter_beam_update(u8 *moby)
{
    vu0_q saved[2];
    vu0_q origin;
    vu0_q offset;
    vu0_q glow_pos;
    vu0_q beam_end;
    vu0_q to_target;
    vu0_q end;
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 hit;

    read(&origin, moby + 0x10);
    vector_random_speed(&offset, 0.25f, 0.45f);
    glow_pos = vu0_add_xyz(offset, origin);
    draw_billboard(&origin, 0x31, 0x60804020, 1, *(f32 *)(vars + 0xD44) * 2.0f, 0.08f, rand_angle());
    draw_billboard(&origin, 0x31, 0x80808080, 1, *(f32 *)(vars + 0xD44) * 1.5f, 0.08f, rand_angle());
    vector_random_speed(&offset, 0.25f, 0.45f);
    put(&glow_pos, vu0_add_xyz(offset, origin));
    draw_billboard(&glow_pos, 0x31, 0x60804020, 1, *(f32 *)(vars + 0xD44) * 2.0f, 0.08f, rand_angle());
    draw_billboard(&glow_pos, 0x31, 0x80808080, 1, *(f32 *)(vars + 0xD44) * 1.5f, 0.08f, rand_angle());
    vector_random_speed(&offset, 0.25f, 0.45f);
    put(&glow_pos, vu0_add_xyz(offset, origin));
    draw_billboard(&glow_pos, 0x31, 0x60804020, 1, *(f32 *)(vars + 0xD44) * 2.0f, 0.08f, rand_angle());
    draw_billboard(&glow_pos, 0x31, 0x80808080, 1, *(f32 *)(vars + 0xD44) * 1.5f, 0.08f, rand_angle());
    put(&beam_end, from_to(origin, *(vu0_q *)(vars + 0xD50)));
    to_target = vu0_sub_xyz((*(BeamTarget **)(vars + 0xD78))->position, origin);
    if (game_frame_count != jitter_beam_last_frame) {
        beam_end = direction_turn_towards(beam_end, to_target, 0, 0.06f);
    }
    jitter_beam_last_frame = game_frame_count;
    beam_end = vu0_resize_copy_in(beam_end, *(f32 *)(vars + 0xD48) * 60.0f, saved);
    put(&beam_end, vu0_add_xyz(beam_end, origin));
    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(&origin, &beam_end, 2, moby, 0);
    if (hit) {
        if (check(&trace_result)) {
            u8 *other = trace_result.entry;
            if ((u8)(other[0x20] ^ 3) == 0) {
                moby_set_state(other, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    if (hit) {
        end = collision_hit_point;
        *(vu0_q *)(vars + 0xD50) = end;
    } else {
        end = beam_end;
        *(vu0_q *)(vars + 0xD50) = end;
    }
    draw_beam_between_points(origin, end, 0xE, 1, 0x4F208020, 0x4F208020, 0x4F208020, 0x4F208020,
                      *(f32 *)(vars + 0xD4C), 1.0f, *(f32 *)(vars + 0xD40));
    draw_beam_between_points(origin, end, 0xE, 1, 0x7F7F7F10, 0x7F7F7F10, 0x7F7F7F10, 0x7F7F7F10,
                      *(f32 *)(vars + 0xD4C) * 0.5f, 1.0f, -*(f32 *)(vars + 0xD40));
    *(vu0_q *)(vars + 0xD60) = end;
}
