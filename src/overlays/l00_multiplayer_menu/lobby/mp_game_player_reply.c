/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 mp_session;

typedef struct { u8 b[0x100]; } Blob1;
typedef struct { u8 pad[0x20]; s32 f20; Blob1 data; } PlayerListRecord;

/* Reply callback for the player list: appends one named record with its 0x100-byte data, and
   after the last one (or on an error status) ends the wait and stores the status. */
void mp_game_player_reply(u8 *reply) {
    u8 *game = *(u8 **)(mp_session + 0x48);
    PlayerListRecord *record;
    s32 *count = (s32 *)(game + 0x1B00);
    if (*(s32 *)(reply + 0x18) == 0) {
        record = (PlayerListRecord *)(game + 0x1B04) + (*count)++;
        record->f20 = *(s32 *)(reply + 0x1C);
        text_to_utf8_n_mp((s32)record, (s32)(reply + 0x20), 0x20);
        record->data = *(Blob1 *)(reply + 0x40);
        if (*(u8 *)(reply + 0x144) != 1) return;
    }
    *(s8 *)(game + 0x20) = 0;
    *(s32 *)(game + 0x24) = *(s32 *)(reply + 0x18);
}
