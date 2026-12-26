#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

// Set a state value for selected modes, then notify the state handler.
extern void overlay_set_occlusion_fallback(s32);
extern s32 pending_game_state;
extern s32 current_level;
extern s32 occlusion_fallback_mode;
/* When the pending game state is 3 or 4, sets the value at `occlusion_fallback_mode` to 2 for some values of
   `current_level` and passes it to `overlay_set_occlusion_fallback`. */
void occlusion_apply_level_fallback(void) {
    s32 index;
    if ((u32)(pending_game_state - 3) >= 2U) return;
    index = current_level - 0xB;
    if ((u32)index < 0x13U) {
        switch (index) {
        case 0: break; case 1: break; case 2: break; case 3: break;
        case 4: break; case 5: break; case 6: break;
        case 7: occlusion_fallback_mode = 2; break;
        case 8: break;
        case 9: occlusion_fallback_mode = 2; break;
        case 10: break; case 11: break; case 12: break;
        case 13: break; case 14: break;
        case 15: occlusion_fallback_mode = 2; break;
        case 16: break; case 17: break;
        case 18: occlusion_fallback_mode = 2; break;
        }
    }
    overlay_set_occlusion_fallback(occlusion_fallback_mode);
}
