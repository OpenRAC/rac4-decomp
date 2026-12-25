#include "common.h"
#include "names/pal/game.h"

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

extern s32 D_0021E714;
extern s32 D_0021E718;
extern void func_0046C6B0(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_00453D50(s16 *);
extern s32 func_L06_0049C768(void);
extern u8 *func_00511CC0(s32);
extern s32 area_contains_point(u128, s32);
extern s32 func_0046BE78(u8 **, u8 *, s32);
extern void hero_teleport(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);

// State machine of a moby: state 1 waits for the countdown at vars+0xA; state 2 tests which of the two
// entries of func_00511CC0 is inside area vars+0, and moves on to state 3 when exactly one is;
// state 3 calls `hero_teleport` from one to the other and goes back to state 1.
void func_L06_0049C508(u8 *moby) {
    Vars *vars;
    s32 inside_mask;
    s32 i;
    u8 *hero;
    u8 *point;

    if (D_0021E714 != 0 || D_0021E718 != 1) {
        func_0046C6B0(moby);
        return;
    }
    vars = *(Vars **)(moby + 0xAC);
    if (moby[0x20] == 0) {
        if (vars->area0 == -1) {
            func_0046C6B0(moby);
            return;
        }
        vars->busy = 0;
        vars->timer = 0;
        func_00474368(moby, 2, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (func_00453D50(&vars->timer)) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L06_0049C768() != 0) {
            break;
        }
        inside_mask = 0;
        for (i = 0; i < 2; i++) {
            if (area_contains_point(*(u128 *)(func_00511CC0(i) + 0xA0), vars->area0)) {
                inside_mask |= 1 << i;
            }
        }
        if (inside_mask == 0 || inside_mask == 3) {
            break;
        }
        i = inside_mask & 1;
        inside_mask = 1;
        hero = func_00511CC0(i);
        vars->from = hero;
        if (vars->area1 != -1 && area_contains_point(*(u128 *)(hero + 0xA0), vars->area1)) {
            break;
        }
        vars->to = func_00511CC0(inside_mask - i);
        func_00474368(moby, 3, -1);
        break;
    case 3:
        if (func_L06_0049C768() != 0 ||
            (vars->area1 != -1 && area_contains_point(*(u128 *)(vars->from + 0xA0), vars->area1))) {
            func_00474368(moby, 2, -1);
            break;
        }
        vars->busy = 1;
        if (func_0046BE78(&point, vars->to, 0)) {
            hero_teleport(vars->from, point, point + 0x10, -1, 1, 1, 0, 1);
            vars->timer = (s32)((f32)vars->secs * 50.0f);
            func_00474368(moby, 1, -1);
        }
        vars->busy = 0;
        break;
    }
}
