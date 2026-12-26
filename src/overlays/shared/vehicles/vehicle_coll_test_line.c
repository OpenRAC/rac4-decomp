/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q point;
    vu0_q f10;
    vu0_q normal;
} Contact;

typedef struct {
    u8 pad0[0x18];
    s32 object;
    s32 kind;
    Contact contact;
    u8 pad50[0x30];
} Hit;

extern Hit collision_hit;
extern s32 coll_test_line_pieces(vu0_q *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q from, vu0_q to, vu0_q ones) {
    vu0_q saved[1];
    vu0_q away = vu0_sub_xyz(to, from);
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(away, away), ones);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The same, seen from the point at from. */
static __inline__ f32 distance_from(const vu0_q *from, vu0_q to) {
    return distance2(*from, to, vu0_ones());
}

/* Whether a is less than b. */
static __inline__ u8 nearer(f32 a, f32 b) {
    struct { u8 on; } result;

    result.on = a < b;
    return result.on;
}

/* Looks for the first thing between two points: what the ray meets, or the scenery if that is nearer. */
s32 vehicle_coll_test_line(vu0_q from, vu0_q to) {
    if (coll_test_line_pieces(&from, &to)) {
        Hit hit;
        Contact *contact;
        f32 distance;

        contact = &collision_hit.contact;
        distance = distance_from(&from, contact->point);
        hit.contact.point = contact->point;
        hit.contact.normal = contact->normal;
        hit.object = collision_hit.object;
        if (!coll_test_line(&from, &to, 6, 0, 0) || nearer(distance, distance2(from, contact->point, vu0_ones()))) {
            Contact *back = &collision_hit.contact;

            back->point = hit.contact.point;
            back->normal = hit.contact.normal;
            collision_hit.object = hit.object;
            collision_hit.kind = 0xC;
        }
        return 1;
    }
    return coll_test_line(&from, &to, 4, 0, 0);
}
