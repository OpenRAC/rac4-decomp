/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x48];
    u8 active;
    u8 pad49[3];
    s32 delay;
    u8 pad50[0x30];
} Beam;

typedef struct {
    u8 pad0[0xA8];
    u8 active;
    u8 padA9[3];
    s32 delay;
} Slot;

typedef struct Moby Moby;

typedef struct {
    s32 player;
    Moby *target;
    s16 targetId;
    u8 padA[8];
    u8 locked;
    u8 hit;
    u8 pad14[0x20];
    s32 *start[4];
    u8 pad44[0xC];
    vu0_q direction;
    Beam beams[4];
} Vars;

struct Moby {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[2];
    u16 id;
    u8 padB4[0xC];
    vu0_q axes[3];
};

typedef struct {
    void (*notify)(void *, Moby *);
} Weapon;

extern void *player_get(s32);
extern f32 rand_range_signed(f32, f32);
extern void tether_beam_spray_sparks(Moby *, Moby *, s32, s32, s32, f32, f32);
extern void tether_beam_update_strands(Moby *, Moby *, vu0_q);

static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* A vector lengthened or shortened by up to a twentieth. */
static __inline__ vu0_q vary(vu0_q v, f32 low, f32 high) {
    f32 rate = rand_range_signed(low, high);

    return scaled(v, rate);
}

static __inline__ vu0_q jitter(vu0_q axis, vu0_q k, f32 low, f32 high) {
    f32 rate = rand_range_signed(low, high);

    return scaled(vu0_scale_xyz(axis, k), rate);
}

static __inline__ void add_to(vu0_q *out, vu0_q v) {
    *out = vu0_add_xyz(*out, v);
}

/* Frees the beams from their target. */
static __inline__ void release(Vars *vars) {
    if (vars != NULL && vars->locked) {
        qzero_f4(&vars->direction);
        vars->target = NULL;
        vars->locked = 0;
        vars->hit = 0;
    }
}

/* Starts all beams again, each with its own delay. */
static __inline__ void restart(Vars *vars) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Slot *slot = (Slot *)((s32)vars + i * 0x80);

        slot->delay = *vars->start[i] - 3;
        slot->active = 1;
    }
}

/* Aims an object's four beams at a target: a new target starts them again, a held one is hit when each beam's delay is over. */
void tether_beam_aim_at_target(Weapon *weapon, Moby *moby, Moby *target, vu0_q start) {
    Vars *vars;
    s32 i;

    if (moby == NULL || target == NULL) {
        return;
    }
    vars = moby->vars;
    if (vars == NULL) {
        return;
    }
    weapon->notify(vars->player != -1 ? player_get(vars->player) : NULL, target);
    if (vars->target != target) {
        release(vars);
        restart(vars);
    }
    if (!vars->locked) {
        vu0_q *axes = moby->axes;
        vu0_q *direction = &vars->direction;
        vu0_q ten = vu0_const_x(0x41200000);
        f32 low = 0.95f;
        f32 high = 1.05f;

        vars->target = target;
        vars->locked = 1;
        vars->targetId = target->id;
        *direction = jitter(axes[0], ten, low, high);
        add_to(&vars->direction, jitter(axes[1], ten, low, high));
        add_to(&vars->direction, vary(vu0_scale_xyz(axes[2], vu0_const_x(0x41700000)), low, high));
        vu0_normalize(direction);
        restart(vars);
    } else {
        for (i = 0; i < 4; i++) {
            Slot *slot = (Slot *)((s32)vars + i * 0x80);

            if (slot->delay > 0) {
                slot->delay--;
            } else if (!vars->hit) {
                vars->hit = 1;
                slot->active = 0;
                tether_beam_spray_sparks(moby, target, 30, -1, 10, 0.4f, 20.0f);
            } else {
                tether_beam_spray_sparks(moby, target, -1, 10, 20, 0.6f, 20.0f);
            }
        }
    }
    tether_beam_update_strands(moby, vars->target, start);
}
