/* cflags: */
/* C from the PAL source src/pal/game/save/memcard_queue_save.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 memcard_state[];
extern s32 memcard_save_clock;
extern s32 current_level;
s32 D_0021F16C = 0;
extern s32 cd_read_clock(void *);
extern void scf_convert_to_local_time(void *);
extern void save_pack_game_data(s32);

static inline u8 *card(void) {
    return memcard_state;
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
    *(u16 *)(job + 0x18) = D_0021F16C;
    *(s32 *)(job + 0x1B0) = 0;
    if (level == -1) {
        *(s32 *)(memcard_state + 0x34 + D_0021F16C * 32) = current_level;
    } else {
        *(s32 *)(memcard_state + 0x34 + D_0021F16C * 32) = level;
    }
    if (*(s32 *)(card() + 0x1CC) < 0) {
        *(s32 *)(card() + 0x1D0) = 0;
        *(s32 *)(card() + 0x1CC) = 0x13;
    }
}
