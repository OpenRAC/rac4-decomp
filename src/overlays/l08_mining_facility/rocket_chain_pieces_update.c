/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xD4];
    f32 pitch;
    f32 yaw;
} PieceMoby;

typedef struct {
    u8 pad0[0x20];
    vu0_q position;
    u8 pad30[0x34];
    PieceMoby *moby;
    u8 pad68[8];
    vu0_q f70;
} ChainPiece;

typedef struct {
    u8 pad0[0x1F0];
    s32 piece_count;
} ChainGroup;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u8 mode_flags;
    u8 pad35[0x77];
    void *vars;
} ChainOwnerMoby;

typedef struct {
    u8 pad0[0xBC];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} ClassHookMoby;

extern ClassHookMoby *moby_list;
extern f32 (**class_vtable_get(s16, s32, s32))(void *);
extern f32 math_atan2(f32, f32);
extern void rocket_chain_sum_forces_l08(ChainOwnerMoby *o);
extern void rocket_chain_step_pieces_l08(ChainOwnerMoby *o);
extern void rocket_chain_update_anchors_l08(ChainOwnerMoby *o);
extern void rocket_chain_pieces_check_finished(ChainOwnerMoby *o, s32 group);
extern void chain_explosive_arm(PieceMoby *piece);

/* Returns the horizontal distance between two points. */
static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q other = *b;
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, other))), saved));
}

/* Returns the pitch angle of the line from a to b. */
static __inline__ f32 tilt(const vu0_q *a, const vu0_q *b) {
    f32 length = distance_xy(a, b);

    return -math_atan2(length, vu0_lane_z(*b) - vu0_lane_z(*a));
}

/* Returns group i in the pvars. */
static __inline__ ChainGroup *row_at(u8 *vars, s32 i) {
    return (ChainGroup *)(vars + i * 0x1E0);
}

/* Returns item j of group i in the pvars. */
static __inline__ ChainPiece *item_at(u8 *vars, s32 i, s32 j) {
    return (ChainPiece *)(vars + (j * 0x50 + i * 0x1E0));
}

/* Updates the chained pieces of the object, turning each toward the next, and drops further groups while the
 * driving value it asks for is far enough along. */
void rocket_chain_pieces_update(ChainOwnerMoby *o) {
    u8 *vars = o->vars;
    s32 i;
    s32 j;

    if (o->f31 != 0) {
        rocket_chain_sum_forces_l08(o);
        rocket_chain_step_pieces_l08(o);
        rocket_chain_update_anchors_l08(o);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ((ChainGroup *)(vars + i * 0x1E0))->piece_count - 1; j++) {
                ChainPiece *item = (ChainPiece *)(vars + i * 0x1E0 + j * 0x50);

                if ((o->mode_flags ^ 1) & 1) {
                    item->moby->position = item->position;
                    item->moby->yaw = math_atan2(vec_x(item->f70) - vec_x(item->position), vec_y(item->f70) - vec_y(item->position));
                    item->moby->pitch = tilt(&item->position, &item->f70);
                }
            }
        }
    }
    if (o->state < 2) {
        ClassHookMoby *entry = moby_list + *(s32 *)vars;
        f32 (**hook)(void *) = class_vtable_get(entry->class_id, 0x14, 8);
        s32 done = 0;

        if (hook != NULL) {
            while (!done && *(s32 *)(vars + 0x18) < 3) {
                f32 value = (*hook)(entry);

                if (value >= 1.0f) {
                    value = 2.0f;
                }
                if ((*(s32 *)(vars + 0x18) + 1) * 0.33333334f < value) {
                    s32 n;

                    rocket_chain_pieces_check_finished(o, *(s32 *)(vars + 0x18));
                    n = *(s32 *)(vars + 0x18);
                    chain_explosive_arm(item_at(vars, n, row_at(vars, n)->piece_count - 2)->moby);
                    *(s32 *)(vars + 0x18) += 1;
                } else {
                    done = 1;
                }
            }
        }
    }
}
