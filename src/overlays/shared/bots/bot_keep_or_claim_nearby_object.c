/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[7];
    struct Moby *next;
    u8 pad2C[0x80];
    u8 *vars;
    u8 padB0[0xC];
    s16 kind;
} Moby;

typedef struct {
    s32 (*accepts)(Moby *, Moby *);
    s32 f4;
    s32 (*start)(Moby *, Moby *);
} ClaimHooks;

extern Moby *moby_active_list_head[1];
extern ClaimHooks *class_vtable_get(s32, s32, s32);
extern s32 func_L01_005B4EB0(Moby *, Moby *);

/* The square of the distance between two points, level. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(saved[0]);
}

/* Keeps the object that this one is tied to while it is near, or looks for a new one; says if there is one. */
s32 bot_keep_or_claim_nearby_object(Moby *moby) {
    u8 *vars = moby->vars;
    ClaimHooks *hook = class_vtable_get(0x263E, 0, 0x18);
    Moby *other, *last;

    if (hook == 0) {
        return 0;
    }
    last = *(Moby **)(vars + 0x5FC);
    if (last != 0) {
        if (last->state != 0xFE) {
            if (last->state != 0xFD && distance2(moby->position, last->position) < 64.0f
                && hook->accepts(*(Moby **)(vars + 0x5FC), moby)) {
                func_L01_005B4EB0(moby, *(Moby **)(vars + 0x5FC));
                return 1;
            }
        }
    } else {
        for (other = moby_active_list_head[0]; other != 0; other = other->next) {
            if (other->kind == 0x263E && distance2(moby->position, other->position) < 64.0f && hook->accepts(other, moby)) {
                *(Moby **)(vars + 0x5FC) = other;
                *(vu0_q *)(vars + 0x5A0) = other->position;
                hook->start(other, moby);
                func_L01_005B4EB0(moby, *(Moby **)(vars + 0x5FC));
                return 1;
            }
        }
    }
    *(Moby **)(vars + 0x5FC) = 0;
    func_L01_005B4EB0(moby, 0);
    return 0;
}
