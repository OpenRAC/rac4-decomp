/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x28];
    void *f28;
    void *f2C;
    u8 pad30[0x20];
    u8 f50[0x14];
    u8 f64[4];
    f32 f68;
    u8 pad6C[8];
    f32 range;
    u8 pad78[4];
    f32 speed;
    s32 f80;
    u8 pad84[8];
    f32 start_height;
    s32 f90;
    s32 f94;
    u8 pad98[0xDC - 0x98];
    s32 target_value;
    f32 fE0;
    s32 fE4;
    s32 fE8;
    s32 child_moby;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 update_dist;
    u8 pad31;
    s16 draw_dist;
    u16 flags;
    u16 mode;
    u8 pad38[0xAC - 0x38];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern Moby *moby_spawn(s32, s32);
extern void menu_close_all_cancel_request(void);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_update_bounds(Moby *);
extern s32 moby_spawn_child_2087(Moby *);
extern s32 moby_spawn_child_2479(Moby *);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


/* Spawns object 0xB57 just below its owner, turned the same way, with a speed, a range and a
   target value. Mode 1 or 2 also gives it one of two child objects. */
Moby *capture_point_spawn_bolt_crank(Moby *owner, s32 target, s32 child_kind, f32 speed, f32 range) {
    Moby *moby = moby_spawn(0xB57, 0xF0);
    Vars *vars;

    if (moby == 0) {
        return 0;
    }
    moby->update_dist = owner->update_dist;
    moby->draw_dist = owner->draw_dist;
    moby->flags |= 0x20;
    vars = moby->vars;
    vars->f2C = vars->f50;
    vars->f28 = vars->f64;
    moby->mode |= 0x10;
    menu_close_all_cancel_request();
    vars->f68 = 16.0f;
    vars->target_value = target;
    vars->speed = speed;
    vars->fE0 = 1.0f;
    vars->fE4 = 0;
    vars->f80 = -1;
    vars->f90 = 10;
    vars->fE8 = -1;
    vars->f94 = 10;
    moby->position = vu0_turn(join(vu0_xy_const(0, 0), vu0_z_const(0xBDCCCCCD)), owner->basis);
    moby->position = vu0_add_xyz(moby->position, owner->position);
    *(vu0_q *)moby->angle = *(vu0_q *)owner->angle;
    euler_basis(moby, moby->angle);
    vars->start_height = ((f32 *)&moby->position)[2];
    vars->range = range;

    moby_set_state(moby, 0, -1);
    moby_update_bounds(moby);
    if (child_kind == 1) {
        vars->child_moby = moby_spawn_child_2087(moby);
    } else if (child_kind == 2) {
        vars->child_moby = moby_spawn_child_2479(moby);
    }
    return moby;
}
