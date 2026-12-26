#include "pal/moby_hit_lookup.h"
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

typedef struct {
    u8 pad0[0x18];
    u8 *last_attacker;
    u8 pad1C[8];
    s16 memory_timer;
} Hits;

extern Target D_L11_0023EF00[];

extern void moby_update_tint(u8 *, u8 *);
extern s32 timer_tick_short(s16 *);
extern s32 func_L11_00493E18(u8 *);
extern void moby_set_tint(u8 *, s32, s32, s32);

// Hit check that remembers the last attacker (vars+0x68): it forgets it when that moby is gone
// (state 0xFE/0xFD) or the timer at vars+0x74 runs out. On a hit from the moby in slot +0x2C of
// D_L11_0023EF00 whose attacker passes func_L11_00493E18 and is not the remembered one, it remembers it
// for 100 frames, plays the reaction and returns the hit's damage (+0x2C); otherwise 0.
f32 moby_take_new_hit(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Hits *memory;
    u8 *hit;

    moby_update_tint(moby, NULL);
    memory = (Hits *)(vars + 0x50);
    if (memory->last_attacker != NULL) {
        if (memory->last_attacker[0x20] == 0xFE) {
            goto clear;
        }
        if (memory->last_attacker[0x20] == 0xFD) {
            goto clear;
        }
    }
    if (timer_tick_short((s16 *)(vars + 0x74)) != 0) {
    clear:
        memory->last_attacker = NULL;
    }
    if (moby[0x2C] == 0xFF || (&D_L11_0023EF00[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    moby[0x2C] = 0xFF;
    if (hit != NULL && *(u8 **)(hit + 0x20) != NULL && func_L11_00493E18(*(u8 **)(hit + 0x20)) != 0 &&
        memory->last_attacker != *(u8 **)(hit + 0x20)) {
        memory->last_attacker = *(u8 **)(hit + 0x20);
        memory->memory_timer = 100;
        moby_set_tint(moby, 1, 0, 0);
        return *(f32 *)(hit + 0x2C);
    }
    return 0.0f;
}
