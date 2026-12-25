#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    s32 first, second;
    u8 pad14[8];
    s32 third, fourth, percentage;
} Record;

extern s32 func_0054AB40(s32 item, s32 index);
extern const Record *func_0054A9B0(s32 record);
extern void func_L01_0064FD68(s32 arg0);
extern s32 level_challenge_count(s32 item);
extern s32 func_L01_006C1130(s32 item);
extern s32 text_get(s32 id);
extern s32 libc_sprintf(char *, char *, ...);
extern void func_L01_005D7478(s32, char *);
extern s32 func_0048A230(void *q, s32 a, void *buf);
extern s32 voice_stream_play(void *q, s32 a, s32 b, s32 c, s32 d);

extern s32 level_challenge_flags[];
extern s32 game_frame_count;
extern char D_00359400[];
extern char D_002204D0[];
extern s32 D_00222DF8;
s32 D_002204E0 = 0;

/* Marks a level challenge as done, once: grants its rewards, the level and all-levels completion
   rewards when due, and shows a message with the reward when `game_frame_count` is at least 6. */
void challenge_complete(s32 level, s32 index) {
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
    if ((level_challenge_flags[group] >> bit) & 1) {
        return;
    }
    level_challenge_flags[group] |= 1 << bit;
    func_L01_0064FD68(func_0054AB40(level, index));
    if (level_challenge_count(level) >= 15) {
        func_L01_0064FD68(func_L01_006C1130(level));
    }
    all_complete = 1;
    for (i = 1; i < 20; i++) {
        if (func_L01_006C1130(i) != 0 && level_challenge_count(i) < 15) {
            all_complete = 0;
            break;
        }
    }
    if (all_complete) {
        func_L01_0064FD68(0xBC);
    }
    if (game_frame_count < 6) {
        return;
    }
    challenge = func_0054A9B0(func_0054AB40(level, index));
    buf = D_00359400;
    fmt = D_002204D0;
    name = text_get(challenge->first);
    label = text_get(0x2A);
    bonus = (s32)((f32)challenge->percentage * 0.01f) * 100;
    libc_sprintf(buf, fmt, name, label, bonus, text_get(0x282));
    func_L01_005D7478(0, buf);
    if (func_0048A230(&D_00222DF8, D_002204E0, 0) == 0) {
        D_002204E0 = voice_stream_play(&D_00222DF8, 4, 6, 0, 0);
    }
}
