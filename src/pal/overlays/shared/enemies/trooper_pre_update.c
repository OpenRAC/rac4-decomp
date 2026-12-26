/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q f0[4];
} Hit;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 hit_slot;
    u8 pad2D[0xAC - 0x2D];
    struct TrooperVars *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q rotation;
} Moby;

typedef struct TrooperVars {
    u8 pad0[0x50];
    vu0_q f50;
    Moby *target;
    u8 pad64[0x74 - 0x64];
    s32 target_index;
    u8 pad78[0xA0 - 0x78];
    Moby *target_list[32];
    u8 pad120[3];
    u8 f123;
    u8 pad124[0x38F - 0x124];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x4B0 - 0x48B];
    s32 f4B0;
    u8 pad4B4[0x4BC - 0x4B4];
    u8 f4BC;
    u8 pad4BD[0x4D4 - 0x4BD];
    s32 reposition_timer;
    u8 pad4D8[0x4DD - 0x4D8];
    u8 f4DD;
    u8 pad4DE[0x500 - 0x4DE];
    vu0_q target_position;
    vu0_q target_rotation;
} TrooperVars;

typedef struct {
    u8 pad0[0x3C];
    Moby *victim;
} DamageRecord;

typedef struct {
    void (*f0)(Moby *, s32, Moby *);
} Hook;

extern DamageRecord hit_records[];
extern s32 timer_tick_pal(s32 *);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void moby_release_attack_slot(Moby *);
extern s32 moby_get_jump_state_pal(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void frame_queue_push(Moby *);
extern s32 trooper_die(Moby *);
extern s32 encounter_refund_reinforcement(Moby *);
extern Moby *moby_list_take_stored(s32);
extern s32 moby_set_far_drawing(Moby *, f32, f32, f32);
extern s32 target_list_update(Moby *);
extern s32 moby_handle_hit(Moby *);

/* The object's own hit record, or NULL. */
static __inline__ Hit *own_hit(Moby *self) {
    if (self->hit_slot == 0xFF || (&hit_records[0] + self->hit_slot)->victim != self) {
        return NULL;
    }
    return moby_damage_get(self, 0x800, 1);
}

/* Makes an object of the given class and lets its class set it up for its owner. */
static __inline__ Moby *spawn(s32 type, Moby *owner) {
    Moby *object = moby_list_take_stored(type);

    if (object != NULL) {
        Hook *hook = class_vtable_get_pal(type, 0xD, 4);

        if (hook != NULL && hook->f0 != NULL) {
            hook->f0(object, 0, owner);
        }
    }
    return object;
}

/* The distance between two places seen from above. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Updates a walker before its states run: takes its hit, which may split it in two (then it returns 1), sends it on its
   way when its goal is too far off, and keeps the place and heading of its goal. */
s32 trooper_pre_update(Moby *self) {
    TrooperVars *vars = self->vars;
    Hit hit;
    Hit *record;
    s32 was_hit;
    s32 status;
    struct { u8 on; } leave;

    vars->f48A = 0;
    if (self->state == 0x10 || self->state == 0xE || self->state == 0xD || self->state == 0x11) {
        return 0;
    }
    vars->f4BC = 0;
    record = own_hit(self);
    was_hit = 0;
    if (record != NULL) {
        was_hit = 1;
        hit = *record;
    }
    status = moby_handle_hit(self);
    if (status == 2) {
        sound_play_moby_pal(0xE, 0, self);
    } else if (status >= 2) {
        sound_play_moby_pal(0, 0, self);
    }
    if (moby_get_jump_state_pal(self) == 0 && was_hit && vars->f4DD != 0 && rand_range_pal(0.0f, 1.0f) < 0.1f) {
        Moby *first = spawn(0x213A, self);
        Moby *second = spawn(0x213B, self);

        if (first != NULL || second != NULL) {
            trooper_die(self);
            return 1;
        }
    }
    leave.on = 0;
    frame_queue_push(self);
    moby_set_far_drawing(self, 32.0f, -1.0f, 0.0f);
    if ((self->state == 5 || self->state == 3) && vars->f123 == 0 && vars->f4BC != 0 &&
        flat_distance(self->position, vars->target_position) > 7.0f && timer_tick_pal(&vars->reposition_timer) != 0) {
        leave.on = 1;
    }
    if (leave.on) {
        moby_release_attack_slot(self);
        vars->reposition_timer = (rand_int_pal(140, 320) * 5 + 2) / 6;
        encounter_refund_reinforcement(self);
        func_00474368(self, 3, -1);
    }
    target_list_update(self);
    if (vars->target != NULL) {
        vars->target_position = vars->f50;
        vars->target_rotation = vars->target->rotation;
        vars->f4BC = 1;
    } else if (vars->target_index >= 0 && vars->target_list[vars->target_index] != NULL) {
        vars->target_position = vars->target_list[vars->target_index]->position;
        vars->target_rotation = vars->target_list[vars->target_index]->rotation;
        vars->f4BC = 1;
    }
    if (vars->f4B0 >= 0 && timer_tick_pal(&vars->f4B0) != 0) {
        vars->f38F = 0;
        vars->f4B0 = -1;
    }
    return 0;
}
