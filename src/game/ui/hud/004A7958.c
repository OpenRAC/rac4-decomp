#include "common.h"

extern s32 func_004981F8(s32, s32);
extern s32 *func_004A8C68(s32);
extern void func_004A90A0(void);
extern void func_004AF168(void);
extern s32 D_308108[];

/* When hold is set, stores the current weapon as the player's override; otherwise clears the
   override and equips the current weapon. */
void func_004A7958(s32 player, s32 hold) {
    void *menu;
    s32 *temp_v0;
    s32 idx;

    idx = player;
    menu = (void *)((u8 *)D_308108 + (idx * 0xB8));

    if (hold != 0) {
        temp_v0 = func_004A8C68(player);
        *(s32 *)((u32)menu + 0x24) = *temp_v0;
    } else {
        *(s32 *)((u32)menu + 0x24) = 0;
        temp_v0 = func_004A8C68(player);
        func_004981F8(player, *temp_v0);
    }

    func_004A90A0();
    func_004AF168();
}
