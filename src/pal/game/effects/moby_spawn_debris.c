/* cflags: @stackargs @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad0[8];
    u8 f8;
} Class;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
    u8 pad28[0x48 - 0x28];
    s32 f48[1];
} Model;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x54];
    Moby *f54;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Model *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u16 f36;
    u8 pad38[8];
    s32 anim_sequence;
    s32 f44;
    s32 f48;
    s16 f4C;
    u8 pad4E[6];
    u8 anim_id;
    u8 pad55[0x70 - 0x55];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xA8 - 0x9C];
    void (*update_function)(Moby *);
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
    vu0_q fF0;
};

extern u8 moby_class_slot[];
extern Class *extra_class_data[];
extern s32 D_0022155C;

extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern s32 moby_has_bangle(Moby *, s32);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_copy_placement(Moby *, Moby *);
extern void moby_recenter_bounds(Moby *);
extern f32 math_sin(f32);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern void debris_moby_init_vars(Moby *, s32, s32, f32, vu0_q *, vu0_q *, s32, s32, s32);
extern void fading_attachment_update_pal(Moby *);

static __inline__ void euler_basis(Moby *piece, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    piece->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    piece->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    piece->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ s32 part_gone(Moby *moby, s32 part) {
    s32 shown, hidden;

    moby_get_bangle_mask(moby, &shown, &hidden);
    return !((shown >> part) & 1);
}

Moby *moby_spawn_debris(Moby *parent, s32 kind, s32 id, s32 part, vu0_q position, vu0_q *rotation, vu0_q velocity, u8 color, f32 size, f32 spin, s32 life, s32 unused, s32 limit, s32 flags) STACK_ARGS;

/* Creates one flying piece of a moby, unless that part of the parent is already gone. */
Moby *moby_spawn_debris(Moby *parent, s32 kind, s32 id, s32 part, vu0_q position, vu0_q *rotation, vu0_q velocity, u8 color, f32 size, f32 spin, s32 life, s32 unused, s32 limit, s32 flags) {
    Vector angle;
    Vector *from = &angle;
    vu0_q turn;
    Moby *piece;

    angle.q = *rotation;
    if (id != 0xCDB && (kind == 1 || kind == 2)) {
        if (part_gone(parent, part)) {
            return 0;
        }
        if (kind == 2 && !moby_has_bangle(parent, part)) {
            return 0;
        }
    }
    piece = 0;
    if (extra_class_data[moby_class_slot[id]]->f8 < D_0022155C) {
        piece = moby_spawn_pal(id, limit);
    }
    if (piece) {
        f32 s;

        moby_copy_placement(piece, parent);
        piece->position = position;
        piece->f30 = 0xFF;
        piece->fF0 = from->q;
        euler_basis(piece, (f32 *)&piece->fF0);
        if (parent) {
            piece->scale = piece->class_data->f24 * (parent->scale / parent->class_data->f24);
        }
        moby_recenter_bounds(piece);
        piece->mode_flags &= 0xABDB;
        piece->mode_flags |= 0x140;
        if (parent) {
            if (parent->mode_flags & 0x800) {
                piece->mode_flags |= 0x800;
            }
            if (parent->f36 & 0x8000) {
                piece->f36 |= 0x8000;
                piece->f36 &= 0x87FF;
                piece->f36 |= parent->f36 & 0x7800;
            }
        }
        piece->collision = 0;
        piece->pvars->f54 = parent;
        s = math_sin(size * 0.0174532924f * 0.020000001f * 0.5f);
        vector_random_in_shell(&turn, s, s);
        turn = vu0_set_w(turn, vu0_w_float(sqrt_asm(1.0f - s * s)));
        if (kind == 1) {
            if (parent) {
                piece->anim_id = parent->anim_id;
                piece->anim_sequence = piece->class_data->f48[piece->anim_id];
            }
            piece->f44 = 0;
            piece->f48 = 0;
            piece->f4C = 0;
        }
        debris_moby_init_vars(piece, kind, part, spin, &velocity, &turn, color, life, flags);
        piece->update_function = fading_attachment_update_pal;
        piece->mode_flags &= ~2;
    }
    return piece;
}
