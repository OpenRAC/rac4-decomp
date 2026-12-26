#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    void (*fn)(u8 *);
} Hook;

typedef struct {
    s32 linked_moby_indices[2];
    s32 group_a;
    s32 group_b;
    s32 handler_group;
    s32 camera_scene;
    u8 pad18[0x20 - 0x18];
    s32 timer;
} Vars;

typedef struct {
    u8 pad0[0xBC];
    s16 oclass;
    u8 padBE[0x100 - 0xBE];
} Moby;

extern Moby *D_L08_00222714;

extern s32 group_trigger_sequence_start(u8 *);
extern s32 rand_int_pal(s32, s32);
extern void moby_set_anim_frame_pal(void *, s32, f32);
extern s32 moby_group_all_done(s32);
extern s32 moby_group_any_callback_true(s32);
extern void func_00474368(u8 *, s32, s32);
extern void func_L08_00676060(s32);
extern void func_L08_00676190(s32);
extern void camera_scene_start(s32);
extern void moby_set_phase(u8 *, s32);
extern s32 camera_scene_is_showing(s32);
extern s32 timer_tick_pal(void *);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern void group_trigger_spray_effects(u8 *);

/* Waits for its moby groups, then depending on the mode byte at +0x67 activates two linked
   objects, calls `group_trigger_spray_effects`, or raises the value at +0x48 to 1; delays are counted down
   first. */
void group_trigger_sequence_update(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 first;
    u8 flags;
    s32 i;
    Hook *hook;
    f32 progress;

    if (group_trigger_sequence_start(moby) != 0) {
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
            moby_set_anim_frame_pal(moby, 0, rand_int_pal(0, 0x19));
            *(s32 *)(moby + 0x48) = 0;
        }
        if ((vars->group_a != -1 && moby_group_all_done(vars->group_a) != 0) ||
            (vars->group_b != -1 && moby_group_all_done(vars->group_b) != 0)) {
            if (vars->camera_scene != -1 && (vars->group_a == -1 || moby_group_any_callback_true(vars->group_a) == 0) &&
                (vars->group_b == -1 || moby_group_any_callback_true(vars->group_b) == 0)) {
                func_00474368(moby, 3, -1);
            } else {
                func_00474368(moby, 2, -1);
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
            func_L08_00676060(vars->group_a);
            func_L08_00676060(vars->group_b);
            func_L08_00676190(vars->handler_group);
            if (moby[0x20] == 3) {
                camera_scene_start(vars->camera_scene);
            }
            moby_set_phase(moby, 0);
        }
        if (moby[0x20] == 3 && camera_scene_is_showing(vars->camera_scene) == 0) {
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
                vars->timer = (moby[0x20] == 2) ? 12 : 75;
            }
            if (timer_tick_pal(&vars->timer) != 0) {
                for (i = 0; i < 2; i++) {
                    if (vars->linked_moby_indices[i] != -1) {
                        hook = class_vtable_get_pal(D_L08_00222714[vars->linked_moby_indices[i]].oclass, 0x13, 0xC);
                        if (hook != NULL && hook->fn != NULL) {
                            hook->fn((u8 *)&D_L08_00222714[vars->linked_moby_indices[i]]);
                        }
                    }
                }
                moby_set_phase(moby, 1);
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
                vars->timer = (moby[0x20] == 2) ? 25 : 50;
            }
            if (timer_tick_pal(&vars->timer) != 0) {
                group_trigger_spray_effects(moby);
                moby_set_phase(moby, 2);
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
                vars->timer = (moby[0x20] == 2) ? 12 : 200;
            }
            if (timer_tick_pal(&vars->timer) != 0) {
                progress = *(f32 *)(moby + 0x48) + -0.188000083f;
                *(f32 *)(moby + 0x48) = progress;
                if (1.0f <= progress) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    func_00474368(moby, 4, -1);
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
