/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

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
    u8 pad10[0x28 - 0x10];
    f32 f28;
    u8 pad2C[0x44 - 0x2C];
    s32 f44;
    f32 f48;
    s32 f4C;
    u8 pad50[4];
    f32 f54;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 f30;
    u8 f31;
    s16 f32_;
    u8 pad34[0xAC - 0x34];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Flag {
    u8 f;
} Flag;

typedef struct OriginPointer {
    vu0_q *f0;
} OriginPointer;

extern s32 *local_net_id_pointer[1];

extern vu0_q crank_handle_shared_origin[];
OriginPointer crank_handle_shared_origin_ptr = { crank_handle_shared_origin };
void guber_event_read(void *b, void *a, s32 n);
void moby_update_bounds(void *);
void moby_set_state(void *, s32, s32);
void crank_handle_event(u8 *arg0, s32 *arg1);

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
        r.f = b->owner == *local_net_id_pointer[0];
    }
    return r.f;
}

/* Handles a received event: its own machine's event 0 places the object at an offset from a
   shared origin and initializes its private data; every other event goes to the object's event
   handler. */
void crank_handle_setup_event(Moby *moby, Buffer *event) {
    Vars *vars = moby->vars;

    if (is_own(event)) {
        if ((event->flags & 0xF) == 0) {
            vu0_q offset;
            f32 progress;
            f32 speed;
            f32 height;
            s32 owner;
            Vars *v;

            guber_event_read(event, &offset, 0x10);
            guber_event_read(event, &progress, 4);
            guber_event_read(event, &speed, 4);
            guber_event_read(event, &owner, 4);
            vars->fC = owner;
            moby->f30 = 0xFF;
            moby->f32_ = 0xFF;
            v = moby->vars;
            v->f44 = -1;
            v->f28 = speed;
            v->f48 = 1.0f;
            v->f4 = 10;
            v->f8 = 10;
            v->f4C = 0;
            moby->position = vu0_add_xyz(*crank_handle_shared_origin_ptr.f0, offset);
            height = vec_z(moby->position);
            euler_basis(moby, moby->angle);
            v->f54 = height;
            v->f0 = progress;
            moby_set_state(moby, 0, -1);
            moby_update_bounds(moby);
        }
    } else {
        crank_handle_event((u8 *)moby, (s32 *)event);
    }
}
