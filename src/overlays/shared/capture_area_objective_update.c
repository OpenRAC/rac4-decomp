#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void func_L00_005B0038(void *, void *, void *);
extern s32 func_L01_004DDFC8(void *);
extern void capture_objective_update(void *);
extern s32 challenge_check_result(void *);
extern s32 mission_moby_take_out_if_marked(void);
extern void moby_set_state_level(void *, s32, s32);
extern void capture_area_draw_edge_glow(void *);
extern s32 game_state;
extern s32 draw_callbacks;

/* Per-frame update: unless the game state is 2 or the moby is being skipped, in state 1 runs its
   logic, moves to state 2 when `challenge_check_result` reports true, and queues its draw callback. */
void capture_area_objective_update(void *moby) {
    if (game_state != 2 && mission_moby_take_out_if_marked() == 0 && func_L01_004DDFC8(moby) == 0 &&
        *((u8 *)moby + 0x20) == 1) {
        capture_objective_update(moby);
        if (challenge_check_result(moby) != 0) moby_set_state_level(moby, 2, -1);
        func_L00_005B0038(&draw_callbacks, capture_area_draw_edge_glow, moby);
    }
}
