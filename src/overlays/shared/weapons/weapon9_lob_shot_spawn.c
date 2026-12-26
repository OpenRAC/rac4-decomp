/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x26E4];
    void *inventory;
} Hero;

typedef struct {
    vu0_q velocity;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    s32 life_frames;
    s32 f44;
    s32 f48;
    s16 f4C;
    s8 f4E;
    s8 f4F;
    s32 f50;
    u8 pad54[4];
    f32 f58;
    u8 pad5C[4];
    s32 f60;
    s32 f64;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x92 - 0x74];
    s16 f92;
    u8 pad94[0xA0 - 0x94];
    Hero *owner;
    s32 fA4;
} LobShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    LobShotVars *pvars;
    u8 padB0[8];
    s32 parent;
} Moby;

s32 weapon9_lob_shot_life_frames[1] = {0x640};
extern Moby *moby_spawn(s32, s32);
extern void moby_delete(Moby *);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern s32 weapon_get_level(void *, s32);
extern void weapon_set_upgraded_appearance(void *, s32, s32);
extern void object_set_random_heading(Moby *);
extern s32 joint_modifier_slot_acquire(Moby *, s32);

/* Sets a vector to the forward direction (1, 0, 0). */
static __inline__ void set_forward(vu0_q *v) {
    vu0_q r;
    __asm__("qmtc2 $0, %0" : "=j"(r));
    *v = r;
    *v = vu0_set_x(*v, vu0_const_x(0x3F800000));
}

// Spawn a shot for the owner at pos with the given velocity, carried by the hero that fired it.
Moby *weapon9_lob_shot_spawn(s32 owner, vu0_q *pos, vu0_q *velocity, Hero *hero) {
    Moby *moby = moby_spawn(0x24F8, 0xB0);
    LobShotVars *vars;
    s32 sound;

    if (moby != 0 && hero != 0) {
        vars = moby->pvars;
        moby->f32 = 0xFF;
        moby->f30 = 0xFF;
        moby->mode_flags |= 0x100;
        moby->state = 0;
        moby_set_state(moby, 0, -1);
        vars->owner = hero;
        moby->position = *pos;
        vars->velocity = *velocity;
        object_set_random_heading(moby);
        weapon_set_upgraded_appearance(moby, 9, weapon_get_level(vars->owner->inventory, 9));
        if (weapon_get_level(vars->owner->inventory, 9) >= 0x62) {
            vars->fA4 = 2;
        } else if (weapon_get_level(vars->owner->inventory, 9) >= 9) {
            vars->fA4 = 1;
        }
        vars->f60 = 0x1E;
        vars->f4C = 1;
        vars->f64 = 0;
        vars->f50 = 0;
        vars->f44 = 0;
        vars->life_frames = weapon9_lob_shot_life_frames[0];
        vars->f92 = 0;
        set_forward(&vars->f10);
        vars->f30 = vars->f10;
        vars->f20 = vars->f10;
        vars->f58 = 0.026179941f;
        moby->parent = owner;
        sound = joint_modifier_slot_acquire(moby, 0);
        vars->f48 = sound;
        if (sound != -1) {
            s32 handle = projectile_path_alloc(moby, &moby->position, vars->owner, 1.0f, 1.0f, 1.0f);

            vars->f4E = -1;
            vars->f70 = 0;
            vars->f4F = handle;
            moby_update_bounds(moby);
            return moby;
        }
        moby_delete(moby);
        return 0;
    }
    return 0;
}
