/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7968 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

typedef struct { u32 key_id; s32 offset; } E_4F7968;
typedef struct { s32 entry_count; E_4F7968 entries[1]; } T_4F7968;

extern T_4F7968 func_004FA188 __attribute__((section(".sdata")));

/* Looks up a key id in the second library's key table (func_004FA188). Each entry lists the offsets of words the cipher leaves alone.
 * Parameters: key is the key id (the table stores id * 2), out0 receives the offset from the block to the address the offsets count from, out1 the number of offsets, out2 the list. Key 0 or an unknown id gives three zeros. */
void dnas_menu_block_info(u32 key, s32 *out0, s32 *out1, s32 *out2) {
    T_4F7968 *table;
    u32 zero = 0;
    s32 entry_off;
    s32 index;
    s32 *entry_data = 0;
    T_4F7968 *table_hdr;
    if (key > zero) {
        table = &func_004FA188;
        if (table == 0) table = 0;
        entry_off = -1;
        table_hdr = table;
        for (index = 0; index < table_hdr->entry_count; index++) {
            if ((table->entries[index].key_id >> 1) == key) {
                entry_off = table->entries[index].offset;
                break;
            }
        }
        if (entry_off >= 0) {
            entry_data = (s32 *)table_hdr;
            entry_data = (s32 *)&((T_4F7968 *)entry_data)->entries[((T_4F7968 *)entry_data)->entry_count];
            entry_data = (s32 *)((u8 *)entry_data + entry_off);
            *out0 = entry_data[0];
            *out1 = entry_data[1];
            *out2 = (s32)&entry_data[2];
            return;
        }
    }
    *out0 = 0;
    *out1 = 0;
    *out2 = 0;
}
