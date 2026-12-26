#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_06.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 area0;
    s32 area1;
    s16 secs;
    s16 timer;
    u8 *from;
    u8 *to;
    u8 busy;
} Vars;

extern s32 is_multiplayer;
extern s32 local_play_mode;
extern void moby_delete_pal(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 timer_tick_halfword(s16 *);
extern s32 coop_any_hero_is_down(void);
extern u8 *local_hero_get_pal(s32);
extern s32 area_contains_point(u128, s32);
extern s32 respawn_history_find(u8 **, u8 *, s32);
extern void hero_teleport(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);

// State machine of a moby: state 1 waits for the countdown at vars+0xA; state 2 tests which of the two
// entries of `local_hero_get_pal` is inside area vars+0, and moves on to state 3 when exactly one is;
// state 3 calls `hero_teleport` from one to the other and goes back to state 1.
void coop_teammate_warp_update(u8 *moby) {
    Vars *vars;
    s32 inside_mask;
    s32 i;
    u8 *hero;
    u8 *point;

    if (is_multiplayer != 0 || local_play_mode != 1) {
        moby_delete_pal(moby);
        return;
    }
    vars = *(Vars **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        if (vars->area0 == -1) {
            moby_delete_pal(moby);
            return;
        }
        vars->busy = 0;
        vars->timer = 0;
        func_00474368(moby, 2, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (timer_tick_halfword(&vars->timer)) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (coop_any_hero_is_down() != 0) {
            break;
        }
        inside_mask = 0;
        for (i = 0; i < 2; i++) {
            if (area_contains_point(*(u128 *)(local_hero_get_pal(i) + 0xA0), vars->area0)) {
                inside_mask |= 1 << i;
            }
        }
        if (inside_mask == 0 || inside_mask == 3) {
            break;
        }
        i = inside_mask & 1;
        inside_mask = 1;
        hero = local_hero_get_pal(i);
        vars->from = hero;
        if (vars->area1 != -1 && area_contains_point(*(u128 *)(hero + 0xA0), vars->area1)) {
            break;
        }
        vars->to = local_hero_get_pal(inside_mask - i);
        func_00474368(moby, 3, -1);
        break;
    case 3:
        if (coop_any_hero_is_down() != 0 ||
            (vars->area1 != -1 && area_contains_point(*(u128 *)(vars->from + 0xA0), vars->area1))) {
            func_00474368(moby, 2, -1);
            break;
        }
        vars->busy = 1;
        if (respawn_history_find(&point, vars->to, 0)) {
            hero_teleport(vars->from, point, point + 0x10, -1, 1, 1, 0, 1);
            vars->timer = (s32)((f32)vars->secs * 50.0f);
            func_00474368(moby, 1, -1);
        }
        vars->busy = 0;
        break;
    }
}
