/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf7 @divpad */
#include "common.h"

#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    vu0_q position;
    vu0_q last;
    f32 damage;
    s32 age;
    f32 trail_timer;
} ProjectileState;

typedef struct {
    u8 pad[0x18];
    u8 *entry;
    vu0_q point;
} CollContext;

typedef struct {
    u8 pad0[0x1A];
    u16 type;
    u8 pad1C[0x14];
} Query;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, Query *);
extern void damage_record_init(Query *, u8 *, s32, vu0_q, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern void moby_set_state(u8 *, s32, s32);
extern void tracer_shot_spawn_effect(vu0_q *, s32);
extern void moby_delete(u8 *);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_drifting_puff(vu0_q *, s32, s32, f32, f32);
extern void callback_list_append(s32 *, void (*)(u8 *), u8 *);
extern void tracer_shot_draw_beams(u8 *);

extern CollContext trace_result;
extern s32 draw_callbacks;

/* True if the traced hit is a live moby of class 0x186D or 0x10A9. */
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

/* Traces a line, puts a hit moby of those two classes whose state is 3 into state 4, and returns
   the trace result. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, u8 *moby, Query *query)
{
    s32 hit;

    player_mobys_restore_collision_except(-1);
    hit = coll_test_line(from, to, 0, moby, query);
    if (hit) {
        if (check(&trace_result)) {
            u8 *other = trace_result.entry;
            if ((u8)(other[0x20] ^ 3) == 0) {
                moby_set_state(other, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Moves a projectile along its velocity, ends it on a hit or after 60 frames and leaves a trail
   of particles. */
void tracer_shot_update(u8 *moby)
{
    ProjectileState *state = *(ProjectileState **)(moby + 0xAC);
    Query query;
    vu0_q from;
    s32 hit;
    u8 *particle;
    vu0_q step;
    vu0_q *trace_start;

    state->age++;
    step = vu0_resize_copy(state->velocity, 0.6666667f);
    state->position = vu0_add_xyz(state->position, step);
    if ((f32)state->age >= 5.0f) {
        step = vu0_resize_copy(state->velocity, 1.6666667f);
        state->last = vu0_add_xyz(state->last, step);
        step = vu0_resize_copy(state->velocity, 1.6666667f);
        state->position = vu0_add_xyz(state->position, step);
    }
    if ((f32)state->age >= 60.0f) {
        tracer_shot_spawn_effect(&state->position, 0x14);
        moby_delete(moby);
        return;
    }
    trace_start = &state->last;
    if (state->age >= 4) {
        trace_start = &state->position;
    }
    from = *trace_start;
    step = vu0_resize_at(&state->velocity, 0.06666667f);
    damage_record_init(&query, moby, 0x801, step, state->damage);
    query.type = *(u16 *)(moby + 0xBC);
    hit = trace(&from, &state->position, moby, &query);
    if (hit && trace_result.entry != *(u8 **)(moby + 0xB8)) {
        state->position = trace_result.point;
        tracer_shot_spawn_effect(&trace_result.point, 0x14);
        moby_delete(moby);
        return;
    }
    state->trail_timer += 0.5f;
    if (state->trail_timer > 1.0f) {
        particle = particle_spawn_drifting_puff(&state->position, 0, 0x1560FF60, rand_range(0.1f, 0.5f), 1050.0f);
        if (particle != 0) {
            particle[1] = 0;
        }
        state->trail_timer -= 1.0f;
    }
    callback_list_append(&draw_callbacks, tracer_shot_draw_beams, moby);
}
