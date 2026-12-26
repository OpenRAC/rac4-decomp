#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 tactical_map_ready;
extern u8 draw_callbacks;
extern void func_L01_003CF580(void);
extern s32 tactical_map_init(void);
extern void tactical_free_expired_cells(void);
extern void moby_set_state(u8 *, s32, s32);
extern void callback_list_append(u8 *, void (*)(void), u8 *);

/* State 0 moves to state 1 once `tactical_map_init` reports success (or falls through when
   `tactical_map_ready` is set); state 1 runs `tactical_free_expired_cells` and queues a draw callback. */
void tactical_map_update(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        if (tactical_map_ready == 0) {
            if (tactical_map_init() != 0) {
                moby_set_state(moby, 1, -1);
            }
            break;
        }
    case 1:
        tactical_free_expired_cells();
        callback_list_append(&draw_callbacks, func_L01_003CF580, moby);
        break;
    }
}
