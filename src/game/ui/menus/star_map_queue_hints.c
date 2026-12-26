/* cflags: */
/* C from the PAL source src/pal/game/ui/menus/star_map_queue_hints.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Retail rows have stride 0x304; the flag byte is at offset 0x300. */
typedef struct Progress {
    u8 unknown0[0x300];
    u8 flags;
    u8 unknown301[3];
} Progress;

typedef struct Totals {
    u8 unknown0[0xC];
    s32 points;
    u8 unknown10[0x11];
    u8 award21;
    u8 unknown22;
    u8 award23;
    u8 award24;
    u8 award25;
} Totals;

extern Progress level_progress[];
extern Totals player_progress;
extern u32 D_00171C14[];
extern s32 current_level;
extern s32 message_voice_play_once(s16, s16);

static inline u32 progressAddress(u32 base, u32 offset)
{
    return base + offset;
}

static inline s32 flagBit(s32 flags, s32 bit)
{
    return (flags >> bit) & 1;
}

/* Queues advice messages according to level progress flags and the player's points and counts. */
void star_map_queue_hints(void)
{
    s32 level;
    for (level = 2; level < 15; level++) {
        Progress *progress = (Progress *)progressAddress(
            (u32)level_progress, ((level - 1) % 20) * sizeof(Progress));
        if (flagBit(progress->flags, 2) && !flagBit(progress->flags, 3))
            message_voice_play_once(0x2FB4, 0x689);
    }
    if (flagBit(level_progress[13].flags, 3) && current_level != 15) {
        message_voice_play_once(0x3310, 0x75B);
        if (D_00171C14[0] & 0x20000000)
            message_voice_play_once(0x2962, 0x2D9);
    }
    if (flagBit(level_progress[1].flags, 3)) {
        if (!flagBit(level_progress[3].flags, 1))
            message_voice_play_once(0x2F4E, 0x630);
        message_voice_play_once(0x2F98, 0x66E);
    }
    if (flagBit(level_progress[13].flags, 1) &&
        +!flagBit(level_progress[13].flags, 3))
        message_voice_play_once(0x3379, 0x7C4);
    if (flagBit(level_progress[10].flags, 1) &&
        +!flagBit(level_progress[10].flags, 3))
        message_voice_play_once(0x333C, 0x787);
    if (flagBit(level_progress[6].flags, 1) &&
        +!flagBit(level_progress[6].flags, 3))
        message_voice_play_once(0x2F37, 0x61A);
    if (flagBit(level_progress[5].flags, 1) &&
        +!flagBit(level_progress[5].flags, 3))
        message_voice_play_once(0x2F34, 0x618);
    if (flagBit(level_progress[4].flags, 1) &&
        +!flagBit(level_progress[4].flags, 3))
        message_voice_play_once(0x2F30, 0x614);
    if (flagBit(level_progress[3].flags, 1) &&
        +!flagBit(level_progress[3].flags, 3))
        message_voice_play_once(0x2F33, 0x617);
    if (player_progress.points >= 15000 && player_progress.award23 >= 4)
        message_voice_play_once(0x2F43, 0x625);
    if (player_progress.points >= 50000 && player_progress.award21 >= 2)
        message_voice_play_once(0x2F4A, 0x62C);
    if (player_progress.points >= 100000 && player_progress.award24 >= 2)
        message_voice_play_once(0x2FA2, 0x677);
    if (player_progress.points >= 150000 && player_progress.award25 >= 2)
        message_voice_play_once(0x2F91, 0x667);
}
