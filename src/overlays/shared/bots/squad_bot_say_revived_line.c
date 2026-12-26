#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *func_L00_005F2FB8(void);
extern s32 func_L00_005E60A0(s32);
extern s32 random_choice_no_repeat(u8 *a0, s32 n, ...);
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 message_playback_state_short[];
extern s16 D_24AD4C[];
extern s32 game_frame_count;

/* Sometimes has the bot say one of its lines 0x2A8B, 0x2A8C (first bot) or 0x2A90 (second bot).
   At most once in 7200 frames, with a one in eight chance. */
void squad_bot_say_revived_line(u8 *moby) {
    s16 message;
    s16 picked;
    u8 bot_id;
    u8 *vars;
    u8 *squad;

    vars = *(u8 **)(moby + 0xAC);
    squad = func_L00_005F2FB8();
    if (vars[0x688] == 0 && moby[0x20] != 0x18 && moby[0x69] != 5 &&
        (game_frame_count - *(s32 *)(squad + 0x44)) >= 0x1C20 && message_playback_state_short[0] != 1 &&
        D_24AD4C[0] <= 0 && func_L00_005E60A0(8) == 0) {
        bot_id = vars[0x679];
        message = -1;
        if (bot_id == 1) {
            picked = random_choice_no_repeat(vars + 0x694, 2, 0x2A8B, 0x2A8C);
            message = picked;
        } else if (bot_id == 2) {
            picked = random_choice_no_repeat(vars + 0x694, 1, 0x2A90);
            message = picked;
        }
        if (message >= 0) {
            *(s32 *)(squad + 0x18) = game_frame_count;
            *(s32 *)(vars + 0x6D4) = (s32)message;
            *(s32 *)(squad + 0x44) = game_frame_count;
            func_L00_005C9638((s32)message, -1, 3, moby, 0.0f, 1.0f, 0.0f, 64.0f);
        }
    }
}
