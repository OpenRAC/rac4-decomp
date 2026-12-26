#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern void vu1_add_data_ref(s32 word_a, s32 tag);

extern u16 appended_vu1_program_size[];
extern s32 appended_vu1_program_chain[];
extern s32 *display_list_cursor;
extern s32 vu1_data_offset;
extern s32 vu1_appended_program_entry;

// VIF packet
void vu1_program_packet_append(void) {
    vu1_add_data_ref((s32)appended_vu1_program_chain, appended_vu1_program_size[0]);
    vu1_data_offset = 0;
    display_list_cursor[0] = 0x10000001;
    display_list_cursor[2] = 0x20000000;
    display_list_cursor[3] = 0xCFCFCFCF;
    display_list_cursor[4] = 0x01000404;
    display_list_cursor[5] = ((s32)&vu1_appended_program_entry >> 3) | 0x14000000;
    display_list_cursor[6] = 0x03000000;
    display_list_cursor[7] = 0x02000000;
    display_list_cursor += 8;
}
