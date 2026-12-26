/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct Hook Hook;

typedef union {
    s32 index[2];
    s64 both;
} Pair;

typedef struct {
    s32 parent;
    u8 pad04;
    u8 f5;
    u8 f6;
    u8 f7;
    s32 f8;
    u8 pad0C[4];
    Pair children;
    s32 f18;
    f32 f1C;
    u8 pad20[0x54 - 0x20];
    s16 f54;
} VehiclePadVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    MobyClass *class_data;
    u8 pad28[0x30 - 0x28];
    u8 update_dist;
    u8 pad31[0x34 - 0x31];
    u16 mode;
    u16 flags;
    u8 pad38[0x60 - 0x38];
    s32 tint_color;
    u8 f64;
    u8 f65;
    u8 f66;
    u8 f67;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    VehiclePadVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

struct Hook {
    s32 kind;
    u8 pad04[0xBC - 4];
    void (*fBC)(Moby *, s32);
};

typedef struct {
    u8 pad000[0x1F0];
    vu0_q f1F0;
    u8 pad200[0x270 - 0x200];
    vu0_q position;
    vu0_q angle;
    u8 pad290[0x2B0 - 0x290];
    Moby *moby;
    u8 pad2B4[0x324 - 0x2B4];
    Hook *hook;
    u8 pad328[0x334 - 0x328];
    Moby *f334;
} Vehicle;

typedef struct {
    f32 x, y, z, w;
} Scale;

extern f32 rand_angle(void);
extern Vehicle *vehicle_get(s32);
extern s32 vehicle_get_count_level(void);
extern s32 vehicle_pad_moby_in_range(Moby *, Moby *);
extern void matrix_make_rotation_z(vu0_q *, f32);
extern void matrix_get_euler_angles(vu0_q *, void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern Vehicle *vehicle_find_by_moby(Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 multiplayer_match_mode;
extern u8 *moby_array;
f32 vehicle_spawn_pad_offset_distance = 4.0f;
typedef struct {
    Scale *sizes;
} Sizes;

extern Scale D_003AB5D0[];

Sizes vehicle_pad_sizes_ptr = {D_003AB5D0};
extern f32 vehicle_pad_turn_angles[];
extern f32 vehicle_pad_spawn_heights[];

static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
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
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b, s32 *acc) {
    vu0_q x = b[0], y = b[1], z = b[2];
    vu0_q p = a[0], q = a[1], r = a[2];

    out[0] = vu0_turn_row(p, x, y, z, *acc);
    out[1] = vu0_turn_row(q, x, y, z, *acc);
    out[2] = vu0_turn_row(r, x, y, z, *acc);
}

/* The object's place moved along its third axis by the height for a kind of mount. */
static __inline__ vu0_q raised(const Moby *moby, const vu0_q *basis, const Hook *hook) {
    return vu0_add_xyz(moby->position, vu0_scale_xyz(basis[2], vu0_load_x(vehicle_pad_spawn_heights[hook->kind])));
}

/* Sets up a mount: hands it to the nearest player's vehicle, or places it and its two parts, with their sizes. */
s32 vehicle_pad_init(Moby *moby) {
    VehiclePadVars *vars = moby->vars;
    s32 acc;

    moby->update_dist = 0xFF;
    moby->f64 = 0x20;
    moby->f65 = 0x40;
    moby->tint_color = 0;
    vars->f1C = rand_angle();
    vars->f54 = -1;
    vars->f6 = 0;
    vars->f7 = 0;
    moby->scale = moby->class_data->scale;
    moby->flags |= 8;
    if (vars->f8 == -1) {
        vars->f5 = 0;
        vars->f8 = 10;
    }
    if (vars->f18 == 0) {
        if (multiplayer_match_mode != 1 && vars->parent == -1 && vars->children.both == -1) {
            Vehicle *guber;
            s32 i;

            for (i = 0, guber = vehicle_get(i); i < vehicle_get_count_level(); i++, guber = vehicle_get(i)) {
                if (guber != 0) {
                    Moby *part = guber->moby;

                    if (part != 0 && vehicle_pad_moby_in_range(moby, part) != 0) {
                        vu0_q turn[3];
                        vu0_q frame[3];
                        Hook *hook = guber->hook;

                        guber->f334 = moby;
                        matrix_make_rotation_z(turn, vehicle_pad_turn_angles[hook->kind]);
                        multiply(frame, turn, moby->basis, &acc);
                        guber->position = part->position = raised(moby, moby->basis, hook);
                        matrix_get_euler_angles(frame, &guber->angle);
                        break;
                    }
                }
            }
        } else {
            s32 i;

            for (i = -1; i < 2; i++) {
                s32 index = i < 0 ? vars->parent : vars->children.index[i];

                if (index != -1) {
                    Moby *part = (Moby *)(moby_array + (index << 8));
                    Hook *hook = class_vtable_get(part->kind, 6, 0xD0);
                    Vehicle *guber;

                    {
                    const vu0_q *basis = moby->basis;
                    euler_basis(moby, moby->angle);
                    moby->mode |= 0x100;
                    {
                    vu0_q turn[3];
                    vu0_q frame[3];
                    matrix_make_rotation_z(turn, vehicle_pad_turn_angles[hook->kind]);
                    multiply(frame, turn, basis, &acc);
                    if (hook != 0 && multiplayer_match_mode != 0) {
                        hook->fBC(part, 0);
                        part->f67 = 8;
                    }
                    part->position = raised(moby, moby->basis, hook);
                    matrix_get_euler_angles(frame, part->angle);
                    }}
                    if (i >= 0) {
                        f32 side = -1.0f;

                        if (i == 0) {
                            side = 1.0f;
                        }
                        part->position = vu0_add_xyz(part->position, vu0_scale_xyz(vu0_scale_xyz(moby->basis[0], vu0_load_x(vehicle_spawn_pad_offset_distance)), vu0_float_x(side)));
                    }
                    guber = vehicle_find_by_moby(part);
                    if (guber != 0) {
                        guber->position = part->position;
                        guber->angle = *(vu0_q *)part->angle;
                        guber->f1F0 = part->position;
                    }
                    moby->basis[0] = vu0_scale_xyz(moby->basis[0], vu0_float_x(vu0_load_f(&vehicle_pad_sizes_ptr.sizes[hook->kind].x)));
                    moby->basis[1] = vu0_scale_xyz(moby->basis[1], vu0_float_x(vehicle_pad_sizes_ptr.sizes[hook->kind].y));
                    moby->basis[2] = vu0_scale_xyz(moby->basis[2], vu0_float_x(vehicle_pad_sizes_ptr.sizes[hook->kind].z));
                }
                if (multiplayer_match_mode == 1) {
                    break;
                }
            }
        }
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
