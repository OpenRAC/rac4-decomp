#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1B0];
    s32 selected_card;
    u8 pad1[0x10];
    s32 f1C4;
    u8 pad2[4];
    s32 queued_state;
    s32 queued_port;
    u8 pad3[8];
    u8 *save_buffer;
    u8 pad4[4];
    s32 save_requested;
} MemcardState;
extern MemcardState memcard_state;
extern s32 memcard_save_clock;
extern u8 save_common_section_buffer[];
extern u8 save_common_write_sections[];
extern s32 cd_read_clock(void *);
extern void scf_convert_to_local_time(void *);
extern s32 save_section_pack(void *, s32, void *);

/* With a card selected and a save requested, packs the common save sections and queues memory
   card operation 0x22 if none is pending; returns whether operation 0x22 is queued. */
s32 memcard_queue_common_save(void)
{
    cd_read_clock(&memcard_save_clock);
    scf_convert_to_local_time(&memcard_save_clock);
    if (memcard_state.selected_card == -1) {
        return 0;
    }
    if (memcard_state.save_requested != 0 && memcard_state.f1C4 < 3 && memcard_state.queued_state < 0) {
        memcard_state.save_buffer = save_common_section_buffer;
        save_section_pack(save_common_section_buffer, 0, save_common_write_sections);
        if (memcard_state.queued_state < 0) {
            memcard_state.queued_state = 0x22;
            memcard_state.queued_port = memcard_state.selected_card;
        }
    }
    return memcard_state.queued_state == 0x22;
}
