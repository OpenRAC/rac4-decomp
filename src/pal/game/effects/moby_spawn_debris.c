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
    vu0_q f10;
    u8 pad20[4];
    Model *f24;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u16 f36;
    u8 pad38[8];
    s32 f40;
    s32 f44;
    s32 f48;
    s16 f4C;
    u8 pad4E[6];
    u8 f54;
    u8 pad55[0x70 - 0x55];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xA8 - 0x9C];
    void (*fA8)(Moby *);
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
    vu0_q fF0;
};

extern u8 moby_class_slot[];
extern Class *extra_class_data[];
extern s32 D_0022155C;

extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern s32 moby_has_bangle(Moby *, s32);
extern Moby *func_0046C1F0(s32, s32);
extern void func_0047C2F0(Moby *, Moby *);
extern void func_00471150(Moby *);
extern f32 math_sin(f32);
extern void func_00472FB8(vu0_q *, f32, f32);
extern void func_0043E538(Moby *, s32, s32, f32, vu0_q *, vu0_q *, s32, s32, s32);
extern void func_004144E0(Moby *);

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
    piece->fC0[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    piece->fC0[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    piece->fC0[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ s32 part_gone(Moby *moby, s32 part) {
    s32 shown, hidden;

    func_0046CAB8(moby, &shown, &hidden);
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
        piece = func_0046C1F0(id, limit);
    }
    if (piece) {
        f32 s;

        func_0047C2F0(piece, parent);
        piece->f10 = position;
        piece->f30 = 0xFF;
        piece->fF0 = from->q;
        euler_basis(piece, (f32 *)&piece->fF0);
        if (parent) {
            piece->f70 = piece->f24->f24 * (parent->f70 / parent->f24->f24);
        }
        func_00471150(piece);
        piece->f34 &= 0xABDB;
        piece->f34 |= 0x140;
        if (parent) {
            if (parent->f34 & 0x800) {
                piece->f34 |= 0x800;
            }
            if (parent->f36 & 0x8000) {
                piece->f36 |= 0x8000;
                piece->f36 &= 0x87FF;
                piece->f36 |= parent->f36 & 0x7800;
            }
        }
        piece->f98 = 0;
        piece->fAC->f54 = parent;
        s = math_sin(size * 0.0174532924f * 0.020000001f * 0.5f);
        func_00472FB8(&turn, s, s);
        turn = vu0_set_w(turn, vu0_w_float(sqrt_asm(1.0f - s * s)));
        if (kind == 1) {
            if (parent) {
                piece->f54 = parent->f54;
                piece->f40 = piece->f24->f48[piece->f54];
            }
            piece->f44 = 0;
            piece->f48 = 0;
            piece->f4C = 0;
        }
        func_0043E538(piece, kind, part, spin, &velocity, &turn, color, life, flags);
        piece->fA8 = func_004144E0;
        piece->f34 &= ~2;
    }
    return piece;
}
