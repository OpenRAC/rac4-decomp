#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E0B30(void *, s32, s32, s32, f32, s32, s32);
extern s32 anim_passed_frame_mp(void *, f32);
extern void func_L00_005EEA48(void *, s32, s32, s32);
extern s32 trooper_spawn_weapon_effect(void *);

/* Action handler for drawing the weapon: at frame 12 creates the weapon and attaches it to joint
   3; at the end creates two attached pieces. */
s32 trooper_draw_weapon_action(u8 *moby, s32 event) {
    u8 *pvars;
    s32 v;
    s32 weapon;

    pvars = *(u8 **)(moby + 0xAC);
    switch (event) {
    case 1:
        if (anim_passed_frame_mp(moby, 12.0f) != 0) {
            weapon = trooper_spawn_weapon_effect(moby);
            *(s32 *)(pvars + 0x4C8) = weapon;
            func_L00_005EEA48(moby, weapon, 3, 0);
            v = *(s16 *)(pvars + 0x49E) << 16;
            *(s32 *)(pvars + 0x49C) = v;
            *(s16 *)(moby + 0x74) = v >> 11;
            *(s8 *)(pvars + 0x4BF) = event;
        }
        break;
    case 4:
        *(s32 *)(pvars + 0x4C0) = func_L00_005E0B30(moby, *(s32 *)(*(u8 **)(moby + 0x24) + 0x74), 0xB, 5, 0.0f, 0xB, 0xFF);
        *(s32 *)(pvars + 0x4C4) = func_L00_005E0B30(moby, *(s32 *)(*(u8 **)(moby + 0x24) + 0x74), 0xB, 5, 0.0f, 0xC, 0xFF);
        break;
    }
    return 1;
}
