/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Buffer {
    s32 flags;
    s32 f4;
    s32 owner;
} Buffer;

typedef struct Vars {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x24 - 0x14];
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    f32 f38;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 f31;
    s16 f32_;
    u8 pad34[0x64 - 0x34];
    u8 f64_;
    u8 f65;
    u8 pad66[0xAC - 0x66];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Flag {
    u8 f;
} Flag;

extern s32 *D_00220710[1];
typedef struct OriginPointer {
    vu0_q *f0;
} OriginPointer;

extern vu0_q D_00221920[];
OriginPointer D_00221930 = { D_00221920 };
void func_0053CB20(void *b, void *a, s32 n);
void moby_update_bounds(void *);
void func_L41_00441068(u8 *arg0, s32 *arg1);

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

static __inline__ s32 is_own(Buffer *b) {
    Flag r;

    r.f = 0;
    if (b != 0) {
        r.f = b->owner == *D_00220710[0];
    }
    return r.f;
}

/* Handles an event for a capture point. A type 0 event from this machine sets the point up at
   its offset from the level origin with the given progress; events from other machines go to the
   capture point event handler. */
void func_L41_004412A0(Moby *moby, Buffer *event) {
    Vars *vars = moby->vars;

    if (is_own(event)) {
        if ((event->flags & 0xF) == 0) {
            vu0_q offset;
            f32 progress;
            f32 radius;
            s32 kind;
            s32 owner;
            Vars *v;

            func_0053CB20(event, &offset, 0x10);
            func_0053CB20(event, &progress, 4);
            func_0053CB20(event, &kind, 4);
            func_0053CB20(event, &owner, 4);
            vars->fC = owner;
            moby->f30 = 0xFF;
            moby->f32_ = 0xFF;
            moby->f64_ = 0xF;
            moby->f65 = 0x40;
            v = moby->vars;
            v->f4 = 10;
            v->f8 = 10;
            v->f24 = 0;
            moby->position = vu0_add_xyz(*D_00221930.f0, offset);
            v->f38 = vec_z(moby->position);
            radius = progress;
            euler_basis(moby, moby->angle);
            v->f10 = -1;
            v->f30 = -1;
            v->f0 = radius;
            v->f2C = 0;
            moby_update_bounds(moby);
        }
    } else {
        func_L41_00441068((u8 *)moby, (s32 *)event);
    }
}
