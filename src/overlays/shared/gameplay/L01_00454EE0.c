/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/resident_data.h"

struct D171D38 {
    u8 unk0[0x18];
    s32 unk18[1][4];
    u8 unk28[0x20];
    s32 unk48[1][4];
};

extern s32 control_layout[];
extern s32 camera_invert_yaw[][10];
extern struct D171D38 D_00171D38;
extern s32 camera_invert_pitch[][10];

extern void func_00522868(void *, s32);
extern void func_L01_00456190(void);

/* Start of a lesson: clears the camera invert options stored for the player's control layout,
   calls func_00522868 on the player with 2 or 3, resets the lesson's timers and gives the player
   a private copy of the pad data. */
void func_L01_00454EE0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    camera_invert_yaw[control_layout[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][*(u8 *)(vars + 0x3C)] = 0;
    D_00171D38.unk48[control_layout[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][*(u8 *)(vars + 0x3C)] = 0;
    camera_invert_pitch[control_layout[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][*(u8 *)(vars + 0x3C)] = 0;
    D_00171D38.unk18[control_layout[*(s32 *)(*(u8 **)(vars + 0x48) + 0x2F10)]][*(u8 *)(vars + 0x3C)] = 0;

    if (*(s32 *)vars == 0) {
        func_00522868(*(void **)(vars + 0x48), 2);
    } else {
        func_00522868(*(void **)(vars + 0x48), 3);
    }
    *(s16 *)(vars + 0x40) = 0;
    *(s32 *)(vars + 0x44) = 0;
    *(s32 *)(vars + 0x68) = 0;
    *(s32 *)(vars + 0x6C) = 0;
    func_L01_00456190();
}
