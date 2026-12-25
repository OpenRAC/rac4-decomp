/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L01_00506E90(void *);
extern s32 func_L01_00506DD8(void *);
extern void func_L01_00506D68(void *);
extern void func_L01_00506F58(void *);
extern s32 moby_handle_hit(void *p);
extern void moby_update_tint(void *, s32);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern void func_L00_00658420(f32);
extern void moby_delete(void *);
extern void moby_set_state(void *object, s32 new_state, s32 param);
extern void moby_set_anim(void *, s32, s32, f32);
extern void func_L00_0061E5D0(void *, s32, s32);
extern void func_L01_005A1B38(void *);
extern void func_L00_005F15B8(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void func_L01_00507038(void *);
extern u8 *moby_spawn(s32, s32);
extern void func_0047B9B8(void *, void *);
extern void moby_update_bounds(void *);
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 *hero_pointers[];
extern s32 draw_callbacks;
f32 D_00222700 = 3.5f;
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
s32 func_L01_00506848(u8 *moby) {
    Data *vars = *(Data **)(moby + 0xAC);
    f32 health_ratio;
    s32 take_hits;
    s32 i;

    if (func_L01_00506E90(moby)) {
        if (vars->f458 != 0 && func_L01_00506DD8(moby) != 0) {
            func_L01_00506D68(moby);
        }
        return 0;
    }
    vars->f294 = D_00222700;
    func_L01_00506F58(moby);
    take_hits = 1;
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= 0.0f) {
        s32 b;
        if (D_0021E824 != 0) {
            take_hits = 0;
        } else {
            b = D_0021E828;
            if (b == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= 0.0f) take_hits = 0;
            else if (D_0021E824 != 0 || b != 1) take_hits = 0;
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
    func_L01_00593D50(moby, 32.0f, -1.0f, 0.0f);
    func_L00_00658420(vars->health / (f32)vars->max_health);
    health_ratio = vars->health / (f32)vars->max_health;
    if (vars->phase == 0 && health_ratio <= 0.75f) {
        if (vars->f520 != 0) {
            moby_delete(vars->f520);
            vars->f520 = 0;
        }
        moby_set_state(moby, 4, -1);
        if (moby[0x54] != 0x17) {
            moby_set_anim(moby, 0x17, 10, 0.0f);
        }
        vars->phase = 1;
    }
    if (vars->phase == 1 && health_ratio <= 0.45f) {
        if (vars->f520 != 0) {
            moby_delete(vars->f520);
            vars->f520 = 0;
        }
        moby_set_state(moby, 4, -1);
        if (moby[0x54] != 0x17) {
            moby_set_anim(moby, 0x17, 10, 0.0f);
        }
        vars->phase = 2;
    }
    func_L00_0061E5D0(moby, 5, -1);
    func_L01_005A1B38(moby);
    func_L00_005F15B8(moby);
    if (vars->shield_on != 0) {
        callback_list_append(&draw_callbacks, func_L01_00507038, moby);
        if (vars->shield_on != 0 && vars->shield == 0) {
            vars->shield = moby_spawn(0x2706, 0x80);
            if (vars->shield != 0) {
                func_0047B9B8(vars->shield, moby);
                *(f32 *)(vars->shield + 0x70) = *(f32 *)(*(u8 **)(vars->shield + 0x24) + 0x24) * 1.75f;
            }
        }
    }
    if (vars->shield_on == 0 && vars->shield != 0) {
        moby_delete(vars->shield);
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
