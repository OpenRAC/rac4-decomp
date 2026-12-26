#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern void hover_drone_reset(void *);
extern void moby_launch_forward(void *, f32, f32);
extern void moby_start_action(void *, s32, void *, s32, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void hover_drone_jump_anim_callback(void);
typedef struct S { u8 pad[0x50]; s32 flags; } S;
typedef struct O { u8 pad[0xAC]; S *p; } O;
/* For command 0 or 1, applies two per-second values from the parameters as per-frame values,
   starts action 7 and sets state 1; command 1 first sets bits 0xC00 of the pvar word at 0x50. */
void hover_drone_handle_message(O *moby, s32 command, f32 *params) {
    S *pvars = moby->p;
    hover_drone_reset(moby);
    switch (command) {
    case 1:
        pvars->flags |= 0xC00;
        moby_launch_forward(moby, params[0] * 0.016666668f, params[1] * 0.016666668f);
        moby_start_action(moby, 7, hover_drone_jump_anim_callback, 0, 0, 0, 4.5f);
        moby_set_state(moby, 1, 1);
        break;
    case 0:
        moby_launch_forward(moby, params[0] * 0.016666668f, params[1] * 0.016666668f);
        moby_start_action(moby, 7, hover_drone_jump_anim_callback, 0, 0, 0, 4.5f);
        moby_set_state(moby, 1, 1);
        break;
    }
}
