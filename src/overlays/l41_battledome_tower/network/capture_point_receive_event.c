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

typedef struct CapturePointVars {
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
} CapturePointVars;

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
    CapturePointVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Flag {
    u8 f;
} Flag;

extern s32 *local_net_id_pointer[1];
typedef struct OriginPointer {
    vu0_q *f0;
} OriginPointer;

extern vu0_q capture_point_origin_offset[];
OriginPointer capture_point_origin_offset_ptr = { capture_point_origin_offset };
void guber_event_read(void *b, void *a, s32 n);
void moby_update_bounds(void *);
void capture_point_handle_event(u8 *arg0, s32 *arg1);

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

/* Handles an event for a capture point. A type 0 event from this machine sets the point up at
   its offset from the level origin with the given progress; events from other machines go to the
   capture point event handler. */
void capture_point_receive_event(Moby *moby, Buffer *event) {
    CapturePointVars *vars = moby->vars;

    if (is_own(event)) {
        if ((event->flags & 0xF) == 0) {
            vu0_q offset;
            f32 progress;
            f32 radius;
            s32 kind;
            s32 owner;
            CapturePointVars *v;

            guber_event_read(event, &offset, 0x10);
            guber_event_read(event, &progress, 4);
            guber_event_read(event, &kind, 4);
            guber_event_read(event, &owner, 4);
            vars->fC = owner;
            moby->f30 = 0xFF;
            moby->f32_ = 0xFF;
            moby->f64_ = 0xF;
            moby->f65 = 0x40;
            v = moby->vars;
            v->f4 = 10;
            v->f8 = 10;
            v->f24 = 0;
            moby->position = vu0_add_xyz(*capture_point_origin_offset_ptr.f0, offset);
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
        capture_point_handle_event((u8 *)moby, (s32 *)event);
    }
}
