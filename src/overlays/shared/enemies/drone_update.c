/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_005A85F8(void *, s32, s32);
extern void *func_L00_005EAC30(void *);
extern void func_L00_005EB750(void *, s32);
extern void frame_queue_push(s32 arg0);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern void target_list_update(void *p);
extern s32 moby_handle_hit(void *p);
extern f32 D_223D10[];
extern f32 D_223D14[];
extern f32 D_223D18[];
extern f32 D_223D1C[];
extern f32 D_223D20[];
extern u8 D_223D24;
extern s32 D_223D2C[];
extern s32 D_223D30[];
extern u8 D_00223D28;
s32 drone_debug_override_glow = 0;
s32 drone_debug_force_health = 0;

/* Updates the drone each frame: notes whether the enemy it last fired at has run out of health,
   runs the shared enemy updates and, when two debug-like switches are set, overrides its glow
   settings and health. */
void drone_update(u8 *moby) {
    u8 *vars;
    u8 *target;
    u8 *target_health;
    u8 *temp_v1;
    u8 *temp_a0_2;
    u8 *health;

    vars = *(u8 **)(moby + 0xAC);
    if (moby_handle_hit(moby) == 0 && *(s16 *)(vars + 0x2A4) == 1) {
        func_L00_0066D220(0xA, 0, moby);
    }
    func_L00_005EB750(moby, 0);
    func_005A85F8(moby, 5, -1);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
    vars[0x593] = 0;
    if ((u32)(moby[0x20] - 10) < 2) {
        target = *(u8 **)(vars + 0x320);
        if (target == *(u8 **)(vars + 0x574)) {
            target_health = func_L00_005EAC30(target);
            if (target_health != 0 && *(f32 *)target_health <= 0.0f) {
                vars[0x593] = 1;
            }
        }
    }
    target_list_update(moby);
    frame_queue_push((s32)moby);
    if (drone_debug_override_glow != 0) {
        u8 temp_a1 = D_00223D28;
        temp_v1 = *(u8 **)(*(u8 **)(*(u8 **)(moby + 0x24) + 0x74) + 0x18);
        temp_a0_2 = *(u8 **)temp_v1;
        temp_a0_2[2] = temp_a1;
        temp_a0_2[1] = D_223D24;
        *(f32 *)(temp_a0_2 + 0x14) = D_223D10[0];
        *(f32 *)(temp_a0_2 + 0x10) = D_223D14[0];
        *(f32 *)(temp_a0_2 + 0x4) = D_223D18[0];
        *(f32 *)(temp_a0_2 + 0x8) = D_223D1C[0];
        *(f32 *)(temp_a0_2 + 0xC) = D_223D20[0];
        *(f32 *)(temp_a0_2 + 0x18) = (f32)D_223D2C[0];
        *(f32 *)(temp_a0_2 + 0x1C) = (f32)D_223D30[0];
    }
    if (drone_debug_force_health != 0) {
        health = func_L00_005EAC30(moby);
        *(s32 *)(health + 4) = 0x32;
        *(f32 *)health = 50.0f;
    }
}
