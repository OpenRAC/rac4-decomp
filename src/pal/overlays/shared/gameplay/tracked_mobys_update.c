/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct { vu0_q pad, pos; } Object;
typedef struct { u8 pad[0x2EFC]; vu0_q *pos; } Player;
typedef struct { u8 pad[0x14]; s32 count; } State;
extern State online_session_state_pal;
extern Object *tracked_mobys_l01[];
extern s32 tracked_moby_slot_is_free(s32);
extern void tracked_moby_slot_clear(s32);
extern s32 tracked_moby_slot_lacks_20ab(s32);
extern int camera_test_sphere(vu0_q, f32, f32 *);
extern Player *local_hero_get(s32);
extern void tracked_moby_draw_billboards(Object *);

/* Clears the free slots of the tracked moby table, and calls `tracked_moby_draw_billboards` on each class
   0x20AB moby whose sphere passes the camera test. The player distances it computes are not
   used. */
void tracked_mobys_update(void) {
    s32 i, j;
    vu0_q d;
    vu0_q scratch[1];
    for (i = 0; i < 25; i++) {
        if (tracked_moby_slot_is_free(i))
            tracked_moby_slot_clear(i);
        if (tracked_moby_slot_lacks_20ab(i))
            continue;
        if (camera_test_sphere(vu0_set_w(tracked_mobys_l01[i]->pos, vu0_w_const(0x3F00)), 40.0f, NULL) > 0) {
            j = 0;
            if (online_session_state_pal.count > 0) {
                do {
                    d = vu0_sub_xyz(*local_hero_get(j)->pos, tracked_mobys_l01[i]->pos);
                    d = vu0_mul(d, d);
                    scratch[0] = vu0_reduce_scheduled_xyz(d, vu0_ones());
                } while (++j < online_session_state_pal.count);
            }
            tracked_moby_draw_billboards(tracked_mobys_l01[i]);
        }
    }
}
