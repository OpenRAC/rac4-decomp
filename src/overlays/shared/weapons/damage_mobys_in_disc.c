/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Guber Guber;

typedef struct {
    u8 on;
} Flag;

typedef struct {
    u8 pad0[0x1C];
    s32 (*isFriend)(Guber *, s32);
} GuberOps;

struct Guber {
    u32 id;
    u8 pad4[0x10];
    GuberOps *ops;
    u8 pad18[0x2F14 - 0x18];
    s32 team;
};

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x98];
    Moby *parent;
    s16 cls;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    u8 pad0[0x18];
    u8 kind;
    u8 count;
    u16 cls;
    u8 pad1C[0x14];
} Damage;

extern Moby *sphere_hit_mobys[];
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;

extern void damage_record_init(Damage *, Moby *, s32, vu0_q, f32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern Guber *moby_get_guber(Moby *);
extern void moby_damage_queue(Moby *, Damage *);

/* The topmost parent of a moby, up to eight levels. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return ((p1 = m->parent) != NULL) ?
           (((p2 = p1->parent) != NULL) ?
            (((p3 = p2->parent) != NULL) ?
             (((p4 = p3->parent) != NULL) ?
              (((p5 = p4->parent) != NULL) ?
               (((p6 = p5->parent) != NULL) ?
                (((p7 = p6->parent) != NULL) ?
                 (((p8 = p7->parent) == NULL) ? p7 : p8)
                : p6)
               : p5)
              : p4)
             : p3)
            : p2)
           : p1)
          : m;
}

/* The guber of a moby if it is of the player group, else 0. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = moby_get_guber(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* Whether a moby exists and is not of class 0x20E3, 0x20AB or 0x268B. */
static __inline__ Flag can_be_hit(const Moby *moby) {
    Flag result;

    result.on = 0;
    if (moby != 0 && moby->cls != 0x20E3 && moby->cls != 0x20AB) {
        result.on = moby->cls != 0x268B;
    }
    return result;
}

/* Whether a moby is of class 0x205C, probably a crate. */
static __inline__ Flag is_crate(const Moby *moby) {
    Flag result;

    result.on = moby != 0 && moby->cls == 0x205C;
    return result;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 height_over(vu0_q offset, const vu0_q *basis) {
    return dot(offset, basis[2]);
}

/* Damages the mobys around a point that lie in the plane of the attacker, and returns how many were hit. */
s32 damage_mobys_in_disc(Moby *self, vu0_q center, s16 *crate_wait, f32 radius, f32 amount) {
    Damage damage;
    s32 hits = 0;
    s32 i;
    s32 count;

    damage_record_init(&damage, self, 0x8801, vu0_zero_r(), amount);
    damage.kind = 9;
    damage.count = 1;
    damage.cls = self->cls;
    count = coll_test_sphere(&center, 0x1001, self, 0, radius);
    for (i = 0; i < count && i < 5; i++) {
        Moby *moby = sphere_hit_mobys[i];
        Moby *root;
        Guber *owner;
        Guber *player;

        if (!can_be_hit(moby).on) {
            continue;
        }
        if (*crate_wait != 0) {
            if (is_crate(moby).on) {
                continue;
            }
        } else if (is_crate(moby).on) {
            *crate_wait = 60;
        }
        root = root_of(self);
        owner = player_of(root);
        player = player_of(moby);
        if (!can_be_hit(moby).on || moby == root) {
            continue;
        }
        if (player != 0 && (owner == 0 || owner->ops->isFriend(owner, player->team))) {
            continue;
        }
        if (moby->cls != 0x2038 && moby->cls != 0x2722) {
            f32 height = height_over(vu0_sub_xyz(moby->pos, center), self->basis);

            if (height > 0.5f || height < -0.3f) {
                continue;
            }
        }
        moby_damage_queue(sphere_hit_mobys[i], &damage);
        hits++;
    }
    return hits;
}
