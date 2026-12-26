/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x48];
    u16 cls;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q direction;
    Moby *moby;
    s32 flags;
    u8 damage_type;
    u8 damage_kind;
    u16 source_class;
    f32 damage;
    s32 f20;
} HitRecord;

extern vu0_q D_00222290;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, HitRecord *);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, HitRecord *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A point along the third axis of an object. */
static __inline__ vu0_q ahead(vu0_q *position, vu0_q *basis, f32 distance) {
    return vu0_add_xyz(vu0_scale_xyz(basis[2], vu0_float_x(distance)), *position);
}

/* The same for a point that is moved in place. */
static __inline__ void set_ahead(vu0_q *out, vu0_q *position, vu0_q *basis, f32 distance) {
    *out = vu0_scale_xyz(basis[2], vu0_float_x(distance));
    *out = vu0_add_xyz(*out, *position);
}

/* Hurts what stands in front of the object: along a long line and in a ball near it. */
void moby_hurt_in_front(Moby *moby, s32 flags, s32 kind, s32 type, f32 damage) {
    HitRecord record;
    vu0_q end;
    vu0_q near;

    record.moby = moby;
    record.flags = flags;
    record.direction = D_00222290;
    record.damage = damage;
    record.f20 = 1;
    record.direction = unit_of(record.direction);
    record.direction = vu0_set_w(record.direction, vu0_w_bits(0x45AFDF66));
    record.damage_type = type;
    record.damage_kind = kind;
    record.source_class = moby->cls;
    end = ahead(&moby->position, moby->basis, moby->scale * 50.0f);
    coll_test_line(&moby->position, &end, 9, moby, &record);
    set_ahead(&near, &moby->position, moby->basis, moby->scale * 5.0f);
    coll_test_sphere(&near, 2.5f, flags, moby, &record);
}
