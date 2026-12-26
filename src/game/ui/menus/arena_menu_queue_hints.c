#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x11];
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
} PlayerProgress;

s32 message_voice_play_once(s32, s32);

static inline s32 testBit(s32 v, s32 n) {
    return (v >> n) & 1;
}
extern PlayerProgress player_progress[];
extern s32 D_00171C14[];
extern s32 current_level;
extern u8 level_progress[];

/* Queues advice messages according to level progress flags and the player's points and counts. */
void arena_menu_queue_hints(void) {
    if (testBit(level_progress[0xC0C], 3)) {
        message_voice_play_once(0x294F, 0x2C6);
        message_voice_play_once(0x2F98, 0x66E);
    }
    if ((testBit(level_progress[0x2A34], 3)) && current_level != 0xF) {
        message_voice_play_once(0x3310, 0x75B);
        if (D_00171C14[0] & 0x20000000) {
            message_voice_play_once(0x2962, 0x2D9);
        }
    }
    if (testBit(level_progress[0x604], 3)) {
        message_voice_play_once(0x2F97, 0x66D);
    }
    if ((testBit(level_progress[0x2A34], 1)) && !(testBit(level_progress[0x2A34], 3))) {
        message_voice_play_once(0x3379, 0x7C4);
    }
    if ((testBit(level_progress[0x2128], 1)) && !(testBit(level_progress[0x2128], 3))) {
        message_voice_play_once(0x333C, 0x787);
    }
    if ((testBit(level_progress[0x1518], 1)) && !(testBit(level_progress[0x1518], 3))) {
        message_voice_play_once(0x2F37, 0x61A);
    }
    if ((testBit(level_progress[0x1214], 1)) && !(testBit(level_progress[0x1214], 3))) {
        message_voice_play_once(0x2F34, 0x618);
    }
    if ((testBit(level_progress[0xF10], 1)) && !(testBit(level_progress[0xF10], 3))) {
        message_voice_play_once(0x2F30, 0x614);
    }
    if ((testBit(level_progress[0xC0C], 1)) && !(testBit(level_progress[0xC0C], 3))) {
        message_voice_play_once(0x2F33, 0x617);
    }
    if (player_progress[0].fC >= 15000 && player_progress[0].f23 >= 4) {
        message_voice_play_once(0x2F43, 0x625);
    }
    if (player_progress[0].fC >= 50000 && player_progress[0].f21 >= 2) {
        message_voice_play_once(0x2F4A, 0x62C);
    }
    if (player_progress[0].fC >= 100000 && player_progress[0].f24 >= 2) {
        message_voice_play_once(0x2FA2, 0x677);
    }
    if (player_progress[0].fC >= 150000 && player_progress[0].f25 >= 2) {
        message_voice_play_once(0x2F91, 0x667);
    }
}
