/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0x88];
    s16 class_id;
} Moby;

typedef struct {
    vu0_q position;
    f32 f10;
    f32 f14;
    f32 yaw;
} Start;

typedef struct {
    void (*f0)(Moby *, s32, Start *);
} Hook;

typedef struct {
    u8 pad0[0x34];
    f32 f34;
} Part;

extern Moby *moby_list_take_stored(s32);
extern f32 rand_angle(void);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 *moby_get_motion_vars(Moby *);
extern Part *moby_pvar_header_word0c(Moby *);

static __inline__ void place(Moby *moby, vu0_q pos) {
    Start start;
    Hook *hook;
    s32 *guber;
    Part *part;

    start.position = pos;
    start.f10 = 0.0f;
    start.f14 = 0.0f;
    start.yaw = rand_angle();
    hook = class_vtable_get(moby->class_id, 0xD, 4);
    if (hook != NULL && hook->f0 != NULL) {
        hook->f0(moby, 5, &start);
    }
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    guber = moby_get_motion_vars(moby);
    if (guber != NULL) {
        *guber &= ~8;
    }
    part = moby_pvar_header_word0c(moby);
    if (part != NULL) {
        part->f34 = 255.0f;
    }
}

/* Makes objects of a class at a place and keeps them in the first free slots of a list; class 0x2051 comes as four, one on each side. */
void moby_list_spawn(Moby **moby_list, vu0_q *pos, s32 class) {
    s32 slot = -1;
    s32 k;
    s32 i;
    Moby *moby;

    for (k = 0; k < 32; k++) {
        if (moby_list[k] == NULL) {
            slot = k;
            break;
        }
    }
    if (slot < 0 || slot >= 32) {
        return;
    }
    if (class == 0x2051) {
        for (i = 0; i < 4; i++) {
            moby = moby_list_take_stored(class);
            if (moby != NULL) {
                vu0_q at;

                moby_list[slot] = moby;
                at = *pos;
                if (i == 0) {
                    at = vu0_add_x(at, vu0_lit_x(1.0f));
                } else if (i == 1) {
                    at = vu0_add_x(at, vu0_lit_x(-1.0f));
                } else if (i == 2) {
                    at = vu0_add_y(at, vu0_lit_x(1.0f));
                } else if (i == 3) {
                    at = vu0_add_y(at, vu0_lit_x(-1.0f));
                }
                place(moby, at);
                slot++;
                if (slot >= 32) {
                    return;
                }
            }
        }
    } else {
        moby = moby_list_take_stored(class);
        if (moby != NULL) {
            moby_list[slot] = moby;
            place(moby, *pos);
        }
    }
}
