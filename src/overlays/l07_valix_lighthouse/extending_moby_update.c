/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    vu0_q offset;
    vu0_q tip;
    f32 extension;
    s32 anchor_index;
    s32 sound_handle;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q axes[3];
    u8 padF0[0x10];
} Moby;

typedef struct {
    void (*on_retracted)(Moby *);
    void (*f4)(Moby *);
    s32 (*allows_extending)(Moby *);
} AnchorHooks;

typedef struct {
    u8 pad00[0x10];
    u8 active;
    u8 pad11[0xB];
    Moby *owner;
} Sound;

extern Moby *moby_array;

extern Sound *sound_from_handle(s16);
extern AnchorHooks *class_vtable_get(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void sound_stop_handle(s32);
extern s32 extending_moby_init_l07(Moby *);
extern void extending_moby_keep_sound_playing(void *);

/* Builds a quadword from xy as the low half and zw as the high half. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Returns whether the sound of this handle belongs to the object and is active. */
static __inline__ s32 plays(Moby *moby, s16 handle) {
    s32 on = 0;
    Sound *sound = sound_from_handle(handle);

    if (sound != NULL && moby == sound->owner) {
        on = sound->active != 0;
    }
    return on;
}

/* Stops the object's sound if it is still playing and clears the handle. */
static __inline__ void silence(Moby *moby, Vars *vars) {
    if (plays(moby, vars->sound_handle)) {
        sound_stop_handle(vars->sound_handle);
        vars->sound_handle = -1;
    }
}

/* Runs an object that swings out from its place and back: out, in, two states at rest, and a wait until the place lets it go. */
void extending_moby_update(Moby *moby) {
    Vars *vars = moby->vars;
    AnchorHooks *hook;
    s32 may_extend;
    f32 rate;

    if (vars == NULL) {
        return;
    }
    if (moby->state == 0) {
        extending_moby_init_l07(moby);
        return;
    }
    vars->tip = vu0_add_xyz(vars->offset, vu0_turn_xyz(join(vu0_xy_const(0x408CCCCD, 0), vu0_z_const(0)), moby->axes));
    rate = 0.00416666688f;
    switch (moby->state) {
    case 1:
        vars->extension += rate;
        if (vars->extension >= 1.0f) {
            vars->extension = 1.0f;
            moby_set_state(moby, 3, -1);
        }
        extending_moby_keep_sound_playing(moby);
        if (vars->anchor_index >= 0) {
            vu0_q size = vu0_load_x(vars->extension);

            moby->position = vu0_add_xyz(vu0_scale_xyz(vars->offset, size), moby_array[vars->anchor_index].position);
        }
        break;
    case 2:
        extending_moby_keep_sound_playing(moby);
        vars->extension -= rate;
        if (vars->extension <= 0.0f) {
            vars->extension = 0.0f;
            moby_set_state(moby, 4, -1);
            if (vars->anchor_index >= 0) {
                hook = class_vtable_get(moby_array[vars->anchor_index].class_id, 0x13, 0xC);
                if (hook != NULL) {
                    hook->on_retracted(&moby_array[vars->anchor_index]);
                }
            }
        }
        if (vars->anchor_index >= 0) {
            vu0_q size = vu0_load_x(vars->extension);

            moby->position = vu0_add_xyz(vu0_scale_xyz(vars->offset, size), moby_array[vars->anchor_index].position);
        }
        break;
    case 3:
        silence(moby, vars);
        if (vars->anchor_index >= 0) {
            moby->position = vu0_add_xyz(vars->offset, moby_array[vars->anchor_index].position);
        }
        break;
    case 4:
        silence(moby, vars);
        if (vars->anchor_index >= 0) {
            moby->position = moby_array[vars->anchor_index].position;
        }
        break;
    case 5:
        may_extend = 1;
        if (vars->anchor_index >= 0) {
            hook = class_vtable_get(moby_array[vars->anchor_index].class_id, 0x13, 0xC);
            if (hook != NULL) {
                may_extend = hook->allows_extending(&moby_array[vars->anchor_index]);
            }
        }
        if (may_extend) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
