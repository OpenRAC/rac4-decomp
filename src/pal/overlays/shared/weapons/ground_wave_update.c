#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern void moby_delete_pal(void *);
extern void func_00474368(void *, s32, s32);
extern void ground_wave_move_forward(void *);
extern void ground_wave_hit_nearby(void *);
extern void ground_wave_emit_debris(void *);

// When the linked vars exist and their +0x10 word is set: in state 0, sets +0x14 to 50 the first
// time (bit 0 of +0xBE), runs three update calls and calls func_00474368(moby, 1, -1) once
// `timer_tick_pal` on +0x14 returns non-zero; in state 1, calls `moby_delete_pal`.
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
                *(s32 *)(vars + 0x14) = 0x32;
            }
            ground_wave_move_forward(moby);
            ground_wave_emit_debris(moby);
            ground_wave_hit_nearby(moby);
            if (timer_tick_pal(vars + 0x14) != 0) {
                func_00474368(moby, 1, -1);
            }
            break;
        }
        case 1:
            moby_delete_pal(moby);
            break;
        }
    }
}
