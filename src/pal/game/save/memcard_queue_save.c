#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern u8 memcard_state_pal[];
extern s32 memcard_save_clock;
extern s32 current_level;
s32 D_0021F1EC = 0;
extern s32 cd_read_clock(void *);
extern void scf_convert_to_local_time(void *);
extern void save_pack_game_data(s32);

static inline u8 *card(void) {
    return memcard_state_pal;
}

/* Stamps the time, packs the save data into `buffer`, records the level for the chosen slot (the
   current one when `level` is -1) and queues the card job that writes it. */
void memcard_queue_save(s32 buffer, s32 level) {
    u8 *job;

    cd_read_clock(&memcard_save_clock);
    scf_convert_to_local_time(&memcard_save_clock);
    job = card();
    save_pack_game_data(buffer);
    *(s32 *)(job + 0x1DC) = buffer;
    *(u16 *)(job + 0x18) = D_0021F1EC;
    *(s32 *)(job + 0x1B0) = 0;
    if (level == -1) {
        *(s32 *)(memcard_state_pal + 0x34 + D_0021F1EC * 32) = current_level;
    } else {
        *(s32 *)(memcard_state_pal + 0x34 + D_0021F1EC * 32) = level;
    }
    if (*(s32 *)(card() + 0x1CC) < 0) {
        *(s32 *)(card() + 0x1D0) = 0;
        *(s32 *)(card() + 0x1CC) = 0x13;
    }
}
