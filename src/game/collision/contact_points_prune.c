/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    u8 plane[0x20];
    vu0_q *points;
    u8 pad34[0x25];
    u8 indices[3];
    u8 count;
} Contacts;

typedef struct {
    u8 pad0[0xAC];
    Contacts *contacts;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

/* The vector at v scaled to a length; a zero vector stays zero. The vector of ones is its own. */
/* A vector of ones for one resize. */
static __inline__ vu0_q ones_here(void) {
    vu0_q ones;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones) : : "hi"); /* FAKEMATCH: nothing writes HI; the clobber makes gcse leave the ones in this block, so that they are not shared with the dot products. */
    return ones;
}

/* A vector in memory scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q out, r, sum;
    vu0_q saved[2];
    s32 q;

    vu0_resize_begin(v, length, vu0_sum_acc(vu0_square(out), ones_here(), *acc), r, out, sum, q);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        out = vu0_times_q(r, q);
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q sum[1];

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return vu0_read_x(sum[0]);
}

/* v turned by the three rows of m. */
static __inline__ vu0_q turn(vu0_q v, const vu0_q *m, s32 *acc) {
    return vu0_turn_acc(v, m, *acc);
}

/* a x b. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b, s32 *acc) {
    return vu0_cross_acc(b, a, b, *acc);
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Drops the contact points that the new one, number index, makes needless. For each point, takes the part of its
 * offset at a right angle to direction: another point on the same side as the new one goes, and of three points one
 * of the older two goes if the new one lies outside the angle between them. */
void contact_points_prune(Moby *moby, s32 index, vu0_q *direction) {
    Contacts *contacts = moby->contacts;
    vu0_q offsets[3];
    vu0_q point, along, newest;
    s32 i, n, acc;

    for (n = 2; n != -1; n--) {
    }
    point = turn(contacts->points[contacts->indices[index]], moby->matrix, &acc);
    along = resize(direction, dot(*direction, point, &acc), &acc);
    newest = vu0_sub_xyz(point, along);
    for (i = 0; i < contacts->count; i++) {
        if (contacts->indices[i] == index) {
            set_vec(&offsets[i], &newest);
        } else {
            f32 length;

            offsets[i] = vu0_sub_xyz(contacts->points[contacts->indices[i]], contacts->points[contacts->indices[index]]);
            offsets[i] = turn(offsets[i], moby->matrix, &acc);
            length = dot(*direction, offsets[i], &acc);
            along = resize(direction, length, &acc);
            offsets[i] = vu0_sub_xyz(offsets[i], along);
            if (dot(offsets[i], newest, &acc) > 0.0f) {
                contacts->indices[i] = contacts->indices[contacts->count - 1];
                contacts->count--;
            }
        }
    }
    if (contacts->count == 3) {
        vu0_q sides[2], normals[2];

        for (n = 1; n != -1; n--) {
        }
        for (n = 1; n != -1; n--) {
        }
        sides[0] = cross(offsets[2], offsets[0], &acc);
        sides[1] = cross(offsets[2], offsets[1], &acc);
        normals[0] = cross(offsets[1], offsets[0], &acc);
        normals[1] = cross(offsets[0], offsets[1], &acc);
        if (dot(sides[0], normals[0], &acc) < 0.0f) {
            contacts->indices[1] = contacts->indices[2];
            contacts->count--;
        } else if (dot(sides[1], normals[1], &acc) < 0.0f) {
            contacts->indices[0] = contacts->indices[2];
            contacts->count--;
        }
    }
}
