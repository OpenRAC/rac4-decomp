/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { vu0_q pad, pos; } Object;
typedef struct { u8 pad[0x2EFC]; vu0_q *pos; } Player;
typedef struct { u8 pad[0x14]; s32 count; } State;
extern State online_session_state;
extern Object *D_L01_0039D230[];
extern s32 tracked_moby_slot_is_free(s32);
extern void tracked_moby_slot_clear(s32);
extern s32 tracked_moby_slot_lacks_20ab(s32);
extern int func_0047BDC0(vu0_q, f32, f32 *);
extern Player *local_hero_get(s32);
extern void func_L01_00440830(Object *);

/* Clears the free slots of the tracked moby table, and calls func_L01_00440830 on each class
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
        if (func_0047BDC0(vu0_set_w(D_L01_0039D230[i]->pos, vu0_w_const(0x3F00)), 40.0f, NULL) > 0) {
            j = 0;
            if (online_session_state.count > 0) {
                do {
                    d = vu0_sub_xyz(*local_hero_get(j)->pos, D_L01_0039D230[i]->pos);
                    d = vu0_mul(d, d);
                    scratch[0] = vu0_reduce_scheduled_xyz(d, vu0_ones());
                } while (++j < online_session_state.count);
            }
            func_L01_00440830(D_L01_0039D230[i]);
        }
    }
}
