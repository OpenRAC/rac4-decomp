#include "common.h"
#include "names/levels.h"

typedef struct MobyClass {
    char _p0[0xC];
    u8 sequence_count;
} MobyClass;

typedef struct GunMoby {
    char _p0[0x24];
    MobyClass *moby_class;
    char _p28[0x2D];
    u8 f55;
    char _p56[0x68];
    u8 mode_flags;
} GunMoby;

typedef struct SquadBotVars {
    char _p0[0x67C];
    u8 weapon_model;
    char _p67D[0x4B];
    GunMoby *gun;
} SquadBotVars;

extern void func_L00_005E7538(void *, s32, f32);
extern void squad_bot_set_weapon_model(void *, u8, s32, s32);

/* Handles the events of an action on the bot's gun: clears bit 2 of its mode flags, then on
   events 0, 2 and 4 puts the gun into sequence 2, 0 or 1 when its class has at least three. */
s32 squad_bot_gun_anim_event(void *moby, s32 event) {
    SquadBotVars *vars;
    GunMoby *gun;
    s32 sequence_count;

    vars = *(SquadBotVars **)((char *)moby + 0xAC);
    gun = vars->gun;
    if (gun != 0) {
        gun->mode_flags &= 0xFB;
    }
    if (event == 0) {
        gun = vars->gun;
        if (gun != 0 && gun->moby_class != 0) {
            sequence_count = gun->moby_class->sequence_count;
            if (sequence_count >= 3) {
                gun->f55 |= 0x10;
                func_L00_005E7538(vars->gun, 2, 0.0f);
            }
        }
    } else if (event == 2) {
        squad_bot_set_weapon_model(moby, vars->weapon_model, 0, 0);
        gun = vars->gun;
        if (gun != 0 && gun->moby_class != 0) {
            sequence_count = gun->moby_class->sequence_count;
            if (sequence_count >= 3) {
                gun->f55 |= 0x10;
                func_L00_005E7538(vars->gun, 0, 0.0f);
            }
        }
    } else if (event == 4) {
        squad_bot_set_weapon_model(moby, vars->weapon_model, 0, 0);
        if (vars->gun != 0 && vars->gun->moby_class != 0) {
            sequence_count = vars->gun->moby_class->sequence_count;
            if (sequence_count >= 3) {
                func_L00_005E7538(vars->gun, 1, 0.0f);
            }
        }
    }
    return 1;
}
