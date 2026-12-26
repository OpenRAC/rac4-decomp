/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { s32 joint; u8 pad04[0x3C]; } Point;
typedef struct {
    s32 health;
    u8 pad04[0xC];
    s32 count;
    Point *points;
    u8 pad18[0x64];
    s32 anim;
    u8 pad80[8];
    s32 sound;
    u8 pad8C[8];
    s32 mode;
} Config;
typedef Config *(*GetConfig)(void);
typedef struct { u8 pad00[0x10]; s32 collision; u8 pad14[0x30]; u16 moby_flags; u8 kind; } RiderMobyClass;
typedef struct {
    u8 pad00[0x50];
    f32 health;
    s32 max_health;
    u8 pad58[0xC];
    f32 f64;
    u8 pad68[0x18];
    u8 f80, f81, f82, pad83[3], f86, pad87[5], f8C;
    u8 pad8D[0xD3];
    s32 f160;
} RiderMotionVars;
typedef struct {
    u8 pad00[0x24];
    RiderMobyClass *cls;
    u8 pad28[8];
    u8 f30, f31;
    u16 f32_;
    u16 mode_flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x10];
    RiderMotionVars *vars;
    u8 padB0[0xC];
    s16 class_id;
} Moby;
typedef struct {
    u8 pad00[0x170];
    Moby *rider;
    Config *config;
    GetConfig *table;
    u8 pad17C[0xC54];
    vu0_q center;
} Carrier;

extern GetConfig *class_vtable_get(s32, s32, s32);
extern s32 func_00484098(Moby *);
extern void moby_motion_set_anim_sets(Moby *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_set_target_flags(Moby *, s32);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void carrier_sync_rider(Moby *, Carrier *);
extern void moby_joint_get_scaled_position(Moby *, s32, vu0_q *);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void moby_update_bounds(Moby *);

/* Takes a moby on as the rider of a carrier: loads the settings of its class, sets its health and
   state, and computes the average place of its listed joints. */
void carrier_attach_rider(Moby *carrier, Carrier *vars, Moby *rider) {
    vu0_q place;
    GetConfig *table;
    Config *config;
    RiderMotionVars *rider_vars;
    RiderMobyClass *cls;
    Point *point;
    s32 i;

    table = class_vtable_get(rider->class_id, 3, 8);
    vars->rider = rider;
    vars->table = table;
    config = (*table)();
    vars->config = config;
    cls = rider->cls;
    rider_vars = rider->vars;
    rider->mode_flags &= 0xFFBC;
    rider->mode_flags |= cls->moby_flags & 0x1000;
    rider->collision = cls->collision;
    if (carrier->mode_flags & 0x80) {
        rider->mode_flags |= 0x80;
    } else {
        rider->mode_flags &= 0xFF7F;
    }
    func_00484098(rider);
    moby_motion_set_anim_sets(rider, vars->config->mode, 0);
    rider_vars->f160 |= 0x8000;
    rider->cls->kind = 5;
    rider->f30 = carrier->f30;
    rider->f32_ = carrier->f32_;
    rider->f31 = 1;
    moby_set_state(rider, 2, -1);
    {
        s32 health = (s32)(rider_vars->max_health < 2 ? (f32)config->health : (f32)rider_vars->max_health);

        rider_vars->max_health = health;
        rider_vars->health = health;
    }
        rider_vars->f86 = 0;
    rider_vars->f8C = 1;
    rider_vars->f64 = 2.0f;
    rider_vars->f80 = 30;
    rider_vars->f82 = 120;
    moby_set_target_flags(rider, 8);
    moby_reaction_vars_setup(rider, -1, -1, 2, vars->config->sound, 0xFFFF, 0xFFFF, -1, -1);
    carrier_sync_rider(carrier, vars);
    qzero(&vars->center);
    point = config->points;
    for (i = 0; i < config->count; i++, point++) {
        moby_joint_get_scaled_position(vars->rider, point->joint, &place);
        vars->center = vu0_add_xyz(vars->center, place);
    }
    vars->center = vu0_scale_xyz(vars->center, vu0_float_x(1.0f / config->count));
    moby_set_anim_frame(vars->rider, config->anim, 0.0f);
    moby_update_bounds(rider);
}
