#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MissionProgress {
    u8 pad0[9];
    u8 mission_flag;
    u8 padA[2];
} MissionProgress;

extern s32 game_frame_count;
extern s32 current_level;
extern s32 current_mission;
extern u8 level_progress[];
extern s32 message_playback_state[];
extern s16 D_0024AE4C[];
u8 squad_bot_mission_line_last_index[4] = {0};
extern u8 *squad_get_pal(void);
extern s32 rand_below_pal(s32);
extern s32 random_choice_no_repeat(void *, s32, ...);
extern void message_request_pal(s16, s16, s16, void *, f32, f32, f32, f32);

/* Lets the first bot speak, with a one in four chance, about the current level and mission: one
   set of lines if a flag for that mission is set, another if it is the mission it spoke about
   last. */
void squad_bot_say_mission_line(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *squad = squad_get_pal();
    s32 mission_key;
    s16 message;

    if (vars[0x688] != 0) {
        return;
    }
    if (moby[0x20] == 0x18 || moby[0x69] == 5) {
        return;
    }
    if (message_playback_state[0] == 1 || D_0024AE4C[0] > 0) {
        return;
    }
    if (rand_below_pal(4) != 0) {
        return;
    }
    if (vars[0x679] != 1) {
        return;
    }
    if (current_level == 5 && current_mission == 6) {
        return;
    }
    mission_key = (current_level << 16) | current_mission;
    message = -1;
    if (((MissionProgress *)((current_level - 1) % 20 * 0x304 + current_mission * 12 + level_progress))->mission_flag != 0) {
        message = random_choice_no_repeat(squad_bot_mission_line_last_index, 6, 0x2AA6, 0x2AA9, 0x2AAC, 0x2AAD, 0x2AA5, 0x2AAB);
    } else if (*(s32 *)(squad + 0x34) == mission_key) {
        message = random_choice_no_repeat(squad_bot_mission_line_last_index, 7, 0x2AA6, 0x2AA9, 0x2AAC, 0x2AAD, 0x2AA7, 0x2AA8, 0x2AAA);
    }
    vars[0x682] = 1;
    *(s32 *)(squad + 0x34) = mission_key;
    if (message >= 0) {
        *(s32 *)(squad + 0x18) = game_frame_count;
        *(s32 *)(vars + 0x6D4) = message;
        message_request_pal(message, -1, 3, moby, 1.0f, 1.0f, 0.0f, 64.0f);
    }
}
