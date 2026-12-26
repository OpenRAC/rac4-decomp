#include "common.h"
#include "names/levels.h"

typedef struct BotVars {
    char _p0[0xAC];
    void *fAC;
    char _pB0[0x3A8];
    u8 f458;
    char _p459[0x197];
    s32 f5F0;
    char _p5F4[0x8];
    s32 f5FC;
} BotVars;

typedef struct MountHooks {
    char _p0[0x10];
    s32 (*f10)(s32, void *);
    s32 (*f14)(s32, void *);
} MountHooks;

typedef struct BotMoby {
    char _p0[0xAC];
    BotVars *pvars;
} BotMoby;

extern void func_L00_005DD4A0(void *);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 encounter_refund_reinforcement(u8 *object);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_disable(void *);
extern void func_L01_005B4EB0(void *, s32);

/* Puts a bot into its dead state: gets it off whatever it rides, releases what it holds and sets
   state 0x1B, mode 7. A bot that does not respawn is deleted here unless the flag argument is
   set. */
void bot_die(BotMoby *moby, s32 keep) {
    BotVars *vars;
    MountHooks *hooks;

    vars = moby->pvars;
    if (vars->f5FC != 0) {
        hooks = func_L00_005DEBD0(0x263E, 0, 0x18);
        if (hooks != 0) {
            hooks->f14(vars->f5FC, moby);
            hooks->f10(vars->f5FC, moby);
        }
        vars->f5FC = 0;
        func_L01_005B4EB0(moby, 0);
    }
    encounter_refund_reinforcement((u8 *)moby);
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    moby_set_state_level((u8 *)moby, 0x1B, 7);
    if (vars->f458 == 0) {
        moby_pool_release(moby);
    } else if (keep == 0) {
        if (vars->fAC != 0) {
            func_L00_005DD4A0(vars->fAC);
        }
        vars->fAC = 0;
        vars->f5F0 = 0;
        func_L00_005DD4A0(moby);
    }
}
