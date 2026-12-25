#include "common.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern u8 *func_0047DE20(void);
extern s32 func_00472E40(s32);
extern void func_0045E168(s32, s32, s32);
extern void func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

/* Sometimes has the bot say a line about the target of its order of kind 4, chosen by the
   target's class. At most once in 6000 frames, with a one in four chance; a target of class
   0x2408 also requests a one-time message. */
void func_L01_004A8DF8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = func_0047DE20();
    s32 *order;
    u8 *target;
    s16 class_id;
    s16 message;
    u8 bot_id;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    order = *(s32 **)(vars + 0x6BC);
    if (order == 0) {
        return;
    }
    target = (u8 *)order[1];
    if (target == 0) {
        return;
    }
    if (order[0] != 4) {
        return;
    }
    if (*(s16 *)(target + 0xBC) == 0x2408 && D_0024AE20[0] != 1 && D_0024AE4C[0] <= 0) {
        func_0045E168(0x32F8, 0x743, 2);
    }
    if (game_frame_count - *(s32 *)(squad + 0x3C) < 6000) {
        return;
    }
    if (D_0024AE20[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (func_00472E40(4) != 0) {
        return;
    }
    bot_id = vars[0x679];
    message = -1;
    if (bot_id == 1) {
        class_id = *(s16 *)(*(u8 **)(*(u8 **)(vars + 0x6BC) + 4) + 0xBC);
        if (class_id == 0x202A || class_id == 0x20BF || class_id == 0x2408) {
            message = 0x2A4E;
        } else if (class_id == 0x2722) {
            message = 0x2A4F;
        }
    } else if (bot_id == 2) {
        message = 0x2A4A;
    }
    if (message >= 0) {
        *(s32 *)(squad + 0x18) = game_frame_count;
        *(s32 *)(squad + 0x3C) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = message;
        func_0045DFC8(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
