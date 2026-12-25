/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 *a[64];
    s32 b[64];
    u8 *c[8];
    s32 n220;
    s32 n224;
    s32 n228;
} Type1;

extern u8 *local_hero_get(s32);

/* Record the squared distance from the player to each listed object, then keep the nearest ones. */
void func_L01_0063B1E8(Type1 *list, u8 *player) {
    f32 d[64];
    vu0_q saved[1];
    vu0_q v;
    s32 seen;
    s32 i;

    if (player == 0) {
        player = local_hero_get(0);
    }
    if (list->n224 == 0) {
        return;
    }
    seen = 0;

    for (i = 0; i < 64; i++) {
        if (list->a[i] != 0) {
            list->b[i] = 0;
            seen++;
            v = vu0_sub_xyz(*(vu0_q *)(player + 0xA0), *(vu0_q *)(list->a[i] + 0x10));
            v = vu0_reduce_xyz(vu0_square(v), vu0_ones());
            saved[0] = v;
            vu0_store_x(&d[i], v);
        }
        if (seen == list->n220) {
            break;
        }
    }
    for (i = 0; i < list->n228 && i < list->n220; i++) {
        f32 best = 9999.0f;
        s32 best_index = -1;
        s32 j;

        for (j = 0; j < 64; j++) {
            if (d[j] < best && list->b[j] == 0 && list->a[j] != 0) {
                best = d[j];
                best_index = j;
            }
        }
        list->c[i] = list->a[best_index];
        list->b[best_index] = 1;
    }
}
