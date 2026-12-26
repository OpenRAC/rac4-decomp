/* cflags: -fmove-all-movables */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} MobyClass;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x86];
    s16 class_id;
} Moby;

extern void *moby_get_damage_vars(void *object);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern f32 target_score_moby(u128 *pos, Moby *moby, f32 a, f32 b, f32 c, f32 d, s32 *blocked);
extern Moby *target_mobys[];

/* Returns the unobstructed moby in the target list with the smallest distance from
   `target_score_moby`, among those with a nonzero damage record; with check set it also filters by
   flags, state and class. */
Moby *target_find_nearest(u128 position, s32 filter, f32 a, f32 b, f32 c, f32 d)
{
    s32 i;
    Moby *m;
    Moby *nearest = NULL;
    f32 nearest_distance = 1e8f;
    f32 distance;
    s32 blocked;

    for (i = 0; (m = target_mobys[i]) != NULL; i++) {
        f32 *info = moby_get_damage_vars(m);
        s32 *hook;

        if (info == NULL || *info == 0.0f) {
            continue;
        }
        if (filter) {
            if (m->mode_flags & 2) {
                continue;
            }
            if (m == NULL || m->state == 0xFE || m->state == 0xFD || m->f31 == 0 || m->class_data == NULL
                || m->class_data->f46 != 5) {
                continue;
            }
            if (m->class_id == 0x1A17 || m->class_id == 0x1B27 || m->class_id == 0x1AE6 || m->class_id == 0x1D87) {
                continue;
            }
            hook = class_vtable_get(m->class_id, 6, 0xD0);
            if (hook != NULL && *hook == 1) {
                continue;
            }
        }
        distance = target_score_moby(&position, m, a, b, c, d, &blocked);
        if (blocked == 0 && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = m;
        }
    }
    return nearest;
}
