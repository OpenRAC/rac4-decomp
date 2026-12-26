#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q rows[4];
} Limb;

typedef struct {
    u8 *f00;
    u8 pad004[0x10 - 0x04];
    s32 f10;
    u8 pad014[0x50 - 0x14];
    u8 f50[0x14];
    f32 f64;
    u8 pad068[0x8C - 0x68];
    u8 f8C;
    u8 pad08D[0x170 - 0x8D];
    void *vehicle;
    u8 pad174[0x1CD - 0x174];
    u8 camera_index;
    u8 pad1CE[0x20F - 0x1CE];
    u8 f20F;
    u8 f210;
    u8 pad211;
    u8 f212;
    u8 pad213[0x220 - 0x213];
    Limb f220[2];
    Limb f2A0[5];
    Limb f3E0[3];
    Limb f4A0[3];
    Limb f560[3];
} Vars;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct Moby {
    u8 pad00[0x24];
    MobyClass *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0xBE - 0x74];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void moby_delete(void *);
extern void moby_add_joint_modifier(Moby *, s32, Limb *);
extern void moby_set_state(void *, s32, s32);
extern void autoaim_table_add_moby(Moby *, s32);
extern void *vehicle_state_create(s32, Moby *);
extern void vehicle_stats_init(void *, f32, f32, f32);
extern void hoverbike_reset_pose(Moby *);
typedef struct {
    s32 value;
} Setting;
extern Setting is_multiplayer;
extern s32 local_play_mode;
extern s8 *match_rules;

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



/* Sets a hoverbike up: size, pose, vehicle record, health values and the joints of its model.
   Returns 0 and deletes it when it does not belong in this mode. */
s32 hoverbike_setup(Moby *moby, Vars *vars) {
    s32 i;

    if (vars->f212 && (is_multiplayer.value != 0 || local_play_mode != 1)) {
        moby_delete(moby);
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32 = 0x1FF;
    moby->scale = moby->class_data->scale * 1.2f;
    moby->flags |= 0x100;
    euler_basis(moby, moby->angle);
    vars->f00 = vars->f50;
    moby->flags |= 0x5020;
    if (is_multiplayer.value != 1) {
        vars->f10 = 0;
    }
    vars->f8C = 3;
    vars->f64 = 0.5f;
    moby->fBE &= 0xE7;
    autoaim_table_add_moby(moby, -1);
    vars->vehicle = vehicle_state_create(0x2054, moby);
    if (is_multiplayer.value == 1) {
        vehicle_stats_init(vars->vehicle, 75.0f, 7.0f, 0.0f);
    } else {
        vehicle_stats_init(vars->vehicle, 100.0f, 2.0f, 0.0f);
    }
    vars->camera_index = 0x40;
    moby_add_joint_modifier(moby, 4, &vars->f2A0[0]);
    moby_add_joint_modifier(moby, 7, &vars->f2A0[1]);
    moby_add_joint_modifier(moby, 5, &vars->f2A0[2]);
    moby_add_joint_modifier(moby, 8, &vars->f2A0[3]);
    moby_add_joint_modifier(moby, 6, &vars->f2A0[4]);
    moby_add_joint_modifier(moby, 2, &vars->f220[0]);
    moby_add_joint_modifier(moby, 3, &vars->f220[1]);
    for (i = 0; i < 3; i++) {
        moby_add_joint_modifier(moby, i + 10, &vars->f3E0[i]);
        moby_add_joint_modifier(moby, i + 13, &vars->f4A0[i]);
        moby_add_joint_modifier(moby, i + 16, &vars->f560[i]);
    }
    hoverbike_reset_pose(moby);
    if (is_multiplayer.value == 1 && vars->f20F && match_rules[2] == 0) {
        vars->f20F = 0;
    }
    if (!vars->f20F) {
        moby->f67 = 8;
    }
    if (vars->f210) {
        moby_set_state(moby, 1, -1);
    }
    return 1;
}
