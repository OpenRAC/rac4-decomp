#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern u8 memcard_state_pal[];
extern s32 memcard_save_clock;
extern u8 save_common_section_buffer[];
extern u8 save_common_write_sections[];
extern s32 cd_read_clock(void *);
extern void scf_convert_to_local_time(void *);
extern s32 save_section_pack(void *, s32, void *);

static inline u8 *card(void) {
    return memcard_state_pal;
}

// card check
s32 memcard_queue_common_save(void) {
    u8 *mc;

    cd_read_clock(&memcard_save_clock);
    scf_convert_to_local_time(&memcard_save_clock);
    mc = card();
    if (*(s32 *)(mc + 0x1B0) == -1) {
        return 0;
    }
    if (*(s32 *)(mc + 0x1E4) != 0 && *(s32 *)(mc + 0x1C4) < 3 && *(s32 *)(mc + 0x1CC) < 0) {
        *(u8 **)(mc + 0x1DC) = save_common_section_buffer;
        save_section_pack(save_common_section_buffer, 0, save_common_write_sections);
        if (*(s32 *)(mc + 0x1CC) < 0) {
            *(s32 *)(mc + 0x1CC) = 0x22;
            *(s32 *)(mc + 0x1D0) = *(s32 *)(mc + 0x1B0);
        }
    }
    return *(s32 *)(card() + 0x1CC) == 0x22;
}
