/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 func_L01_00508FD8(void *);
extern s32 func_L01_00508F20(void *);
extern void func_L01_00508EB0(void *);
extern void func_L01_005090A0(void *);
extern s32 moby_handle_hit(void *p);
extern void moby_update_tint(void *, s32);
extern s32 func_L01_00598028(void *, f32, f32, f32);
extern void func_L00_0065B788(f32);
extern void func_0046C6B0(void *);
extern void func_00474368(void *object, s32 new_state, s32 param);
extern void func_00474148(void *, s32, s32, f32);
extern void func_L00_00621708(void *, s32, s32);
extern void func_L01_005A5EB0(void *);
extern void func_L00_005F3FC8(void *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void func_L01_00509180(void *);
extern u8 *func_0046C1F0(s32, s32);
extern void func_0047C2F0(void *, void *);
extern void moby_update_bounds(void *);
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern u8 *hero_pointers[];
extern s32 draw_callbacks;
f32 D_002227B0 = 3.5f;
extern s32 *hero_count_ptr;

typedef struct {
    u8 pad0[0x144];
    u8 *x144;
    s32 x148;
    u8 pad14C[0x470 - 0x14C];
} Slot;
extern Slot cameras[];

typedef struct {
    u8 pad0[0x280];
    f32 health;
    s32 max_health;
    u8 pad288[0x294 - 0x288];
    f32 f294;
    u8 pad298[0x458 - 0x298];
    u8 f458;
    u8 pad459[0x482 - 0x459];
    u8 f482;
    u8 pad483[0x520 - 0x483];
    void *f520;
    u8 pad524[0x52C - 0x524];
    s32 phase;
    u8 pad530[0x548 - 0x530];
    s32 shield_on;
    u8 *shield;
} Data;

/* Per-frame update of the boss: handles hits and its health bar, plays animation 0x17 once
   health drops to 75 and again to 45 percent, keeps the shield effect (class 0x2706) alive while
   its flag is set, and claims free camera slots. Returns 0. */
s32 func_L01_00508990(u8 *moby) {
    Data *vars = *(Data **)(moby + 0xAC);
    f32 health_ratio;
    s32 take_hits;
    s32 i;

    if (func_L01_00508FD8(moby)) {
        if (vars->f458 != 0 && func_L01_00508F20(moby) != 0) {
            func_L01_00508EB0(moby);
        }
        return 0;
    }
    vars->f294 = D_002227B0;
    func_L01_005090A0(moby);
    take_hits = 1;
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= 0.0f) {
        s32 b;
        if (D_0021E8A4 != 0) {
            take_hits = 0;
        } else {
            b = D_0021E8A8;
            if (b == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= 0.0f) take_hits = 0;
            else if (D_0021E8A4 != 0 || b != 1) take_hits = 0;
        }
    }
    if (vars->shield_on != 0) {
        *(s32 *)(moby + 0x98) = 0;
    } else if (vars->health > 0.0f) {
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
    if (take_hits) {
        moby_handle_hit(moby);
    }
    moby_update_tint(moby, 0);
    func_L01_00598028(moby, 32.0f, -1.0f, 0.0f);
    func_L00_0065B788(vars->health / (f32)vars->max_health);
    health_ratio = vars->health / (f32)vars->max_health;
    if (vars->phase == 0 && health_ratio <= 0.75f) {
        if (vars->f520 != 0) {
            func_0046C6B0(vars->f520);
            vars->f520 = 0;
        }
        func_00474368(moby, 4, -1);
        if (moby[0x54] != 0x17) {
            func_00474148(moby, 0x17, 8, 0.0f);
        }
        vars->phase = 1;
    }
    if (vars->phase == 1 && health_ratio <= 0.45f) {
        if (vars->f520 != 0) {
            func_0046C6B0(vars->f520);
            vars->f520 = 0;
        }
        func_00474368(moby, 4, -1);
        if (moby[0x54] != 0x17) {
            func_00474148(moby, 0x17, 8, 0.0f);
        }
        vars->phase = 2;
    }
    func_L00_00621708(moby, 5, -1);
    func_L01_005A5EB0(moby);
    func_L00_005F3FC8(moby);
    if (vars->shield_on != 0) {
        func_00449A28(&draw_callbacks, func_L01_00509180, moby);
        if (vars->shield_on != 0 && vars->shield == 0) {
            vars->shield = func_0046C1F0(0x2706, 0x80);
            if (vars->shield != 0) {
                func_0047C2F0(vars->shield, moby);
                *(f32 *)(vars->shield + 0x70) = *(f32 *)(*(u8 **)(vars->shield + 0x24) + 0x24) * 1.75f;
            }
        }
    }
    if (vars->shield_on == 0 && vars->shield != 0) {
        func_0046C6B0(vars->shield);
        vars->shield = 0;
    }
    if (vars->shield != 0) {
        vu0_q delta = vu0_const_x(0x3FE00000);

        *(u16 *)(vars->shield + 0x34) |= 0x41;
        *(vu0_q *)(vars->shield + 0x10) = *(vu0_q *)(moby + 0x10);
        *(vu0_q *)(vars->shield + 0x10) = vu0_add_z(*(vu0_q *)(vars->shield + 0x10), delta);
        moby_update_bounds(vars->shield);
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        Slot *e = &cameras[i];
        if (e->x144 == NULL) {
            e->x144 = moby;
            e->x148 = 0;
        }
    }
    vars->f482 = 0;
    return 0;
}
