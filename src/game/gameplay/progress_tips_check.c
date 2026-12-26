#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x21 - 0x10];
    u8 f21;
    u8 pad22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[0x36 - 0x26];
    s16 f36;
} PlayerProgress;

extern PlayerProgress player_progress[];

extern s32 level_change_get_to(void);
extern void tip_request_if_unseen(s32 a0, s32 a1, s32 a2);

/* Requests the tips that the current progress values in the save data have unlocked. */
void progress_tips_check(void)
{
    s32 n;

    if (player_progress[0].fC >= 5000) {
        n = player_progress[0].f23;
        if (n >= 2) {
            tip_request_if_unseen(-1, -1, 7);
        }
    }
    if (player_progress[0].fC >= 10000) {
        n = player_progress[0].f23;
        if (n >= 3) {
            tip_request_if_unseen(-1, -1, 9);
        }
    }
    n = player_progress[0].f21;
    if (n > 0) {
        tip_request_if_unseen(-1, -1, 0xD);
    }
    if (player_progress[0].fC >= 50000) {
        n = player_progress[0].f21;
        if (n >= 2) {
            tip_request_if_unseen(-1, -1, 0xC);
        }
    }
    n = player_progress[0].f24;
    if (n > 0) {
        tip_request_if_unseen(-1, -1, 0xE);
    }
    if (player_progress[0].fC >= 100000) {
        n = player_progress[0].f24;
        if (n >= 2) {
            tip_request_if_unseen(-1, -1, 0xF);
        }
    }
    if (level_change_get_to() == 0xB || level_change_get_to() == 0x1F) {
        tip_request_if_unseen(-1, -1, 0xA);
    }
    if (player_progress[0].fC >= 150000) {
        n = player_progress[0].f25;
        if (n >= 2) {
            tip_request_if_unseen(-1, -1, 0x12);
        }
    }
    if (player_progress[0].f36 >= 4) {
        tip_request_if_unseen(-1, -1, 0x14);
    }
}
