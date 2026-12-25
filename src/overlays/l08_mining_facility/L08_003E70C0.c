#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    void (*fn)(u8 *);
} Hook;

typedef struct {
    s32 x0[2];
    s32 group_a;
    s32 group_b;
    s32 x10;
    s32 x14;
    u8 pad18[0x20 - 0x18];
    s32 timer;
} Vars;

typedef struct {
    u8 pad0[0xBC];
    s16 oclass;
    u8 padBE[0x100 - 0xBE];
} Moby;

extern Moby *D_L08_00222694;

extern s32 func_L08_003E74D0(u8 *);
extern s32 rand_int(s32, s32);
extern void moby_set_anim_frame(void *, s32, f32);
extern s32 func_L08_00670C30(s32);
extern s32 moby_group_any_callback_true(s32);
extern void moby_set_state(u8 *, s32, s32);
extern void func_L08_00670FB8(s32);
extern void func_L08_006710E8(s32);
extern void func_L01_005241D8(s32);
extern void func_L01_00591C70(u8 *, s32);
extern s32 func_L01_005243A8(s32);
extern s32 timer_tick(void *);
extern Hook *class_vtable_get(s32, s32, s32);
extern void func_L08_003E7578(u8 *);

/* Waits for its moby groups, then depending on the mode byte at +0x67 activates two linked
   objects, calls func_L08_003E7578, or raises the value at +0x48 to 1; delays are counted down
   first. */
void func_L08_003E70C0(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 first;
    u8 flags;
    s32 i;
    Hook *hook;
    f32 progress;

    if (func_L08_003E74D0(moby) != 0) {
        return;
    }
    switch (moby[0x20]) {
    case 1:
        flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            moby[0xBE] = flags | 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            moby_set_anim_frame(moby, 0, rand_int(0, 0x19));
            *(s32 *)(moby + 0x48) = 0;
        }
        if ((vars->group_a != -1 && func_L08_00670C30(vars->group_a) != 0) ||
            (vars->group_b != -1 && func_L08_00670C30(vars->group_b) != 0)) {
            if (vars->x14 != -1 && (vars->group_a == -1 || moby_group_any_callback_true(vars->group_a) == 0) &&
                (vars->group_b == -1 || moby_group_any_callback_true(vars->group_b) == 0)) {
                moby_set_state(moby, 3, -1);
            } else {
                moby_set_state(moby, 2, -1);
            }
        } else {
            return;
        }
    case 2:
    case 3:
        flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            moby[0xBE] = flags | 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            func_L08_00670FB8(vars->group_a);
            func_L08_00670FB8(vars->group_b);
            func_L08_006710E8(vars->x10);
            if (moby[0x20] == 3) {
                func_L01_005241D8(vars->x14);
            }
            func_L01_00591C70(moby, 0);
        }
        if (moby[0x20] == 3 && func_L01_005243A8(vars->x14) == 0) {
            return;
        }
        switch (moby[0x67]) {
        case 0:
            flags = moby[0xBE];
            if (!(flags & 0x20)) {
                moby[0xBE] = flags | 0x20;
                first = 1;
            } else {
                first = 0;
            }
            if (first) {
                vars->timer = (moby[0x20] == 2) ? 15 : 90;
            }
            if (timer_tick(&vars->timer) != 0) {
                for (i = 0; i < 2; i++) {
                    if (vars->x0[i] != -1) {
                        hook = class_vtable_get(D_L08_00222694[vars->x0[i]].oclass, 0x13, 0xC);
                        if (hook != NULL && hook->fn != NULL) {
                            hook->fn((u8 *)&D_L08_00222694[vars->x0[i]]);
                        }
                    }
                }
                func_L01_00591C70(moby, 1);
            }
            break;
        case 1:
            flags = moby[0xBE];
            if (!(flags & 0x20)) {
                moby[0xBE] = flags | 0x20;
                first = 1;
            } else {
                first = 0;
            }
            if (first) {
                vars->timer = (moby[0x20] == 2) ? 30 : 60;
            }
            if (timer_tick(&vars->timer) != 0) {
                func_L08_003E7578(moby);
                func_L01_00591C70(moby, 2);
            }
            break;
        case 2:
            flags = moby[0xBE];
            if (!(flags & 0x20)) {
                moby[0xBE] = flags | 0x20;
                first = 1;
            } else {
                first = 0;
            }
            if (first) {
                vars->timer = (moby[0x20] == 2) ? 15 : 240;
            }
            if (timer_tick(&vars->timer) != 0) {
                progress = *(f32 *)(moby + 0x48) + 0.01f;
                *(f32 *)(moby + 0x48) = progress;
                if (1.0f <= progress) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    moby_set_state(moby, 4, -1);
                }
            }
            break;
        }
        break;
    case 4:
        flags = moby[0xBE];
        if ((flags ^ 1) & 1) {
            moby[0xBE] = flags | 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first) {
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        break;
    }
}
