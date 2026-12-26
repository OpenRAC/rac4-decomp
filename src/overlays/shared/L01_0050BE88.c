#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern void *func_L00_005F2FB8(void);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s16 D_0024AD4C[];
extern s32 game_frame_count;

// When the global and state checks pass, count up the linked +0x81C word; on
// the second count record `game_frame_count` in the state (+0x18) and in the linked
// object (+0x810).
void func_L01_0050BE88(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    u8 *state = func_L00_005F2FB8();
    if (multiplayer_match_mode == 0 && coop_campaign_active == 0 && state[3] != 0 && D_0024AD4C[0] == 0 &&
        (*(u32 *)(state + 0x1E0) & 1) == 0) {
        s32 counter = *(s32 *)(linked + 0x81C) + 1;
        *(s32 *)(linked + 0x81C) = counter;
        if (counter == 2) {
            *(s32 *)(state + 0x18) = game_frame_count;
            *(s32 *)(linked + 0x810) = game_frame_count;
        }
    }
}
