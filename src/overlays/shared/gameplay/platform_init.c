/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x98 - 0x38];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    void *vars;
} Moby;

typedef struct {
    u8 pad0[0x58];
    u8 is_initialized;
    u8 pad59[0xE0 - 0x59];
    u8 fE0;
    u8 padE1[0xE4 - 0xE1];
    s32 fE4;
    s32 fE8;
    u8 padEC[0xF0 - 0xEC];
    s16 mode;
    s16 fF2;
    f32 top_height;
    f32 ground_height;
    u8 padFC[0x100 - 0xFC];
    Moby *child;
    u8 is_child;
    u8 f105;
    u8 f106;
    u8 pad107[0x10C - 0x107];
    s32 has_child;
    u8 pad110[0x124 - 0x110];
    s32 start_mode;
    u8 pad128[0x13A - 0x128];
    s16 f13A;
    u8 pad13C[0x140 - 0x13C];
    vu0_q start_position;
    u8 pad150[0x160 - 0x150];
    vu0_q f160;
} Vars;

extern s32 current_level;
extern s32 current_mission;
extern Moby *moby_spawn(s32, s32);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_copy_placement(Moby *, Moby *);
extern void platform_part_follow_parent(Moby *);

/* Sets the object up at its height above the ground, with its child object when it has one. Returns 0 when it is already in use. */
s32 platform_init(Moby *moby) {
    Vars *vars = moby->vars;

    if (moby->state != 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    if (vars->start_mode == 0) {
        vars->mode = vars->f13A != -1 ? 5 : 0;
    } else {
        vars->mode = vars->start_mode;
    }
    if ((current_level == 15 || current_level == 35) && current_mission == 3) {
        moby->position = vu0_set_z(moby->position, vu0_lit_x(500.5f));
        vars->top_height = 500.5f;
        vars->ground_height = 500.0f;
    } else {
        vars->top_height = vu0_lane_z(moby->position);
        vars->ground_height = collision_ground_height(moby->position, 0, moby, 0.5f, 64.0f);
    }
    vars->start_position = moby->position;
    vars->f160 = moby->position;
    switch (vars->mode) {
        case 1:
        case 2:
            moby->position = vu0_set_z(moby->position, vu0_load_x(vars->ground_height));
            break;
        case 3:
            moby->position = vu0_set_z(moby->position, vu0_float_x(vars->ground_height - 3.0f));
            break;
    }
    if (vars->is_initialized == 0) {
        vars->is_initialized = 1;
    }
    if (vars->has_child != 0) {
        vars->child = moby_spawn(0x20F0, 0x170);
        if (vars->child != NULL) {
            Vars *child = vars->child->vars;
            moby_copy_placement(vars->child, moby);
            vars->child->mode_flags |= 1;
            vars->child->f31 = 0;
            child->is_child = 1;
            vars->child->collision = vars->child->class_data->collision;
            platform_part_follow_parent(vars->child);
        }
    }
    vars->fE8 = 4;
    vars->f106 = 0;
    vars->fE4 = 0;
    vars->fE0 = 0;
    vars->f105 = 0;
    moby->f36 |= 0x10;
    moby_set_state(moby, 1, -1);
    return 1;
}
