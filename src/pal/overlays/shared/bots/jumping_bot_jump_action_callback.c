#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
typedef struct Type3 Type3;
struct Type1 {
    char pad0[0x24];
    Type3 *f24;
    char pad28[0x70];
    s32 f98;
    char pad9C[0x10];
    Type2 *pvars;
};
struct Type2 {
    char pad0[0x50];
    s32 f50;
    s32 f54;
    char pad58[0x44];
    s32 f9C;
    char padA0[0x171];
    u8 f211;
    char pad212[0x2E8];
    u16 f4FA;
};
struct Type3 {
    char pad0[0x10];
    s32 f10;
};
extern s32 timer_tick_short(void *);
extern void func_00474368(void *, s32, s32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);

/* Callback of the bot's jump action. On start it stops animating and marks the jump; while
   running it restores the animation speed once the delay ends; on end it restores flags and goes
   to state 2. */
s32 jumping_bot_jump_action_callback(Type1 *moby, s32 event) {
    Type2 *vars = moby->pvars;
    if (event == 1) goto case1;
    if (event < 2) {
        if (event == 0) goto case0;
        goto done;
    }
    if (event == 4) goto case4;
    goto done;
case0:
    moby->f98 = 0;
    vars->f4FA = 5;
    vars->f211 = 0;
    vars->f50 |= 0x80;
    goto done;
case1:
    if (timer_tick_short(&vars->f4FA) != 0) {
        moby->f98 = moby->f24->f10;
    }
    moby_jump_sync_anim(moby, 8.5f, 14.5f, 17.0f);
    goto done;
case4:
    moby->f98 = moby->f24->f10;
    vars->f211 = 1;
    vars->f9C = 0;
    vars->f54 |= 0x800;
    vars->f50 &= ~0x80;
    func_00474368(moby, 2, 2);
done:
    return 1;
}
