#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    s32 first, second;
    u8 pad14[8];
    s32 third, fourth, percentage;
} Record;

extern s32 skill_point_find_index(s32 item, s32 index);
extern const Record *skill_point_def_get(s32 record);
extern void reward_grant(s32 arg0);
extern s32 skill_point_count(s32 item);
extern s32 skill_point_get_completion_reward(s32 item);
extern s32 text_get(s32 id);
extern s32 libc_sprintf(char *, char *, ...);
extern void hud_popup_show_message_default(s32, char *);
extern s32 voice_stream_get_state_pal(void *q, s32 a, void *buf);
extern s32 voice_stream_play_pal(void *q, s32 a, s32 b, s32 c, s32 d);

extern s32 skill_point_flags[];
extern s32 game_frame_count;
extern char D_00359400[];
extern char skill_point_reward_message_format[];
extern s32 D_00222EF8;
s32 skill_point_complete_voice_handle = 0;

/* Marks a skill point as done, once: grants its rewards, the level and all-levels completion
   rewards when due, and shows a message with the reward when `game_frame_count` is at least 6. */
void skill_point_complete(s32 level, s32 index) {
    const Record *challenge;
    s32 group;
    s32 bit;
    s32 all_complete;
    s32 i;
    s32 name;
    s32 label;
    s32 bonus;
    char *buf;
    char *fmt;

    group = (level - 1) % 20;
    bit = index - group * 30;
    if ((skill_point_flags[group] >> bit) & 1) {
        return;
    }
    skill_point_flags[group] |= 1 << bit;
    reward_grant(skill_point_find_index(level, index));
    if (skill_point_count(level) >= 15) {
        reward_grant(skill_point_get_completion_reward(level));
    }
    all_complete = 1;
    for (i = 1; i < 20; i++) {
        if (skill_point_get_completion_reward(i) != 0 && skill_point_count(i) < 15) {
            all_complete = 0;
            break;
        }
    }
    if (all_complete) {
        reward_grant(0xBC);
    }
    if (game_frame_count < 6) {
        return;
    }
    challenge = skill_point_def_get(skill_point_find_index(level, index));
    buf = D_00359400;
    fmt = skill_point_reward_message_format;
    name = text_get(challenge->first);
    label = text_get(0x2A);
    bonus = (s32)((f32)challenge->percentage * 0.01f) * 100;
    libc_sprintf(buf, fmt, name, label, bonus, text_get(0x282));
    hud_popup_show_message_default(0, buf);
    if (voice_stream_get_state_pal(&D_00222EF8, skill_point_complete_voice_handle, 0) == 0) {
        skill_point_complete_voice_handle = voice_stream_play_pal(&D_00222EF8, 4, 6, 0, 0);
    }
}
