#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick(void *);
extern void moby_delete(void *);
extern void moby_set_state(void *, s32, s32);
extern void ground_wave_move_forward(void *);
extern void ground_wave_hit_nearby(void *);
extern void ground_wave_emit_debris(void *);

/* Per-frame update of a shockwave moby: for 60 ticks it advances along the ground, hits nearby
   objects and sprays sparks, then it is removed. */
void ground_wave_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (vars != NULL && *(s32 *)(vars + 0x10) != 0) {
        switch (moby[0x20]) {
        case 0: {
            s32 first;
            u8 flags = moby[0xBE];
            if ((flags ^ 1) & 1) {
                first = 1;
                moby[0xBE] = flags | 1;
            } else {
                first = 0;
            }
            if (first != 0) {
                *(s32 *)(vars + 0x14) = 0x3C;
            }
            ground_wave_move_forward(moby);
            ground_wave_emit_debris(moby);
            ground_wave_hit_nearby(moby);
            if (timer_tick(vars + 0x14) != 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        }
        case 1:
            moby_delete(moby);
            break;
        }
    }
}
