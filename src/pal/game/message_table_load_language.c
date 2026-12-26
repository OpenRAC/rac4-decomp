#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, entry_count;
} MessageState;

extern u32 file_decompress_from_disc_buffer(const void *, void *);
extern u8 game_settings[];
extern u8 *message_table;
extern MessageState message_state[];

u8 *message_table_buffer = 0;
s32 *message_table_packed_data = 0;

/* Stores arg0 in byte 0xBD of `game_settings`, unpacks the block of the table at `message_table_packed_data` that
   the value selects into the buffer at `message_table_buffer`, keeps the buffer in `message_table`, stores its
   entry count (first word / 16) and adds the buffer address to the first word of each
   16-byte entry */
void message_table_load_language(u16 arg0)
{
    s32 *table;
    u8 *src;
    s32 i;

    table = message_table_packed_data;
    src = 0;
    if (table == 0 || message_table_buffer == 0) {
        return;
    }
    game_settings[0xBD] = arg0;
    switch (game_settings[0xBD]) {
    case 0:
    case 1:
        src = (u8 *)table + table[0];
        break;
    case 2:
        src = (u8 *)table + table[2];
        break;
    case 3:
        src = (u8 *)table + table[4];
        break;
    case 4:
        src = (u8 *)table + table[6];
        break;
    case 5:
        src = (u8 *)table + table[8];
        break;
    }
    file_decompress_from_disc_buffer(src, message_table_buffer);
    message_table = message_table_buffer;
    message_state[0].entry_count = *(u32 *)message_table >> 4;
    for (i = 0; i < message_state[0].entry_count; i++) {
        *(s32 *)(message_table + i * 16) += (s32)message_table;
    }
}
