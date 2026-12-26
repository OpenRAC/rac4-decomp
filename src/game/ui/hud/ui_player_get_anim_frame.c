#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad[0x10]; s32 v; u8 rest[0x54 - 0x14]; } Rec;
extern Rec ui_player_records[];

/* Word 0x10 of record i of the 0x54-byte table `ui_player_records` for i below 4, else -1. */
s32 ui_player_get_anim_frame(u32 i) {
    if (i < 4) {
        return ui_player_records[i].v;
    }
    return -1;
}
