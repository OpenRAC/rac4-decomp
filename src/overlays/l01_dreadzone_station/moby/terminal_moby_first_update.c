/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad0[0x10];
    f32 base_height;
} TerminalMobyVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x3];
    Class *cls;
    u8 pad28[0x9];
    u8 f31;
    u8 pad32[0x2];
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x24];
    s32 collision;
    u8 pad9C[0x10];
    TerminalMobyVars *vars;
} Moby;

extern s32 game_is_challenge_mode(void);
extern void moby_set_state(void *object, u8 state, s32 type);
extern void moby_delete(void *);

/* First update of the moby: raises it by one unit, keeps its height and enters state 1, or removes it.
 * Returns 1 while in the first state. */
s32 terminal_moby_first_update(Moby *moby) {
    if (moby->state == 0) {
        if (game_is_challenge_mode()) {
            vu0_q p;

            moby->f31 = 0;
            moby->collision = 0;
            moby->flags |= 1;
            moby->scale = moby->cls->scale * 3.0f;
            p = vu0_add_z_lit(moby->position, 1.0f);
            moby->position = p;
            moby->vars->base_height = vec_z(p);
            moby_set_state(moby, 1, -1);
        } else {
            moby_delete(moby);
        }
        return 1;
    }
    return 0;
}
