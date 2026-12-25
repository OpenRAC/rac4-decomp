/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F7968. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u32 key;
    s32 offset;
} PalTransformIndex;

typedef struct {
    s32 count;
    PalTransformIndex index[0];
} PalTransformTable;

extern PalTransformTable dnas_block_key_table __attribute__((section(".sdata")));

/* Looks up a key id in the block key table and returns the block's offset, the number of skipped
   offsets and their list; all zero for key 0 or an unknown id. */
void dnas_block_info_mp_menu(u32 id, s32 *offset_out, s32 *count_out, s32 *entries_out)
{
    PalTransformTable *table;
    u32 zero = 0;
    s32 data_offset;
    s32 i;
    s32 *record = NULL;
    PalTransformTable *index;
    if (id > zero) {
        table = &dnas_block_key_table;
        if (table == NULL) {
            table = NULL;
        }
        data_offset = -1;
        index = table;
        for (i = 0; i < index->count; i++) {
            if ((table->index[i].key >> 1) == id) {
                data_offset = table->index[i].offset;
                break;
            }
        }
        if (data_offset >= 0) {
            record = (s32 *)index;
            record = (s32 *)&((PalTransformTable *)record)->index[((PalTransformTable *)record)->count];
            record = (s32 *)((u8 *)record + data_offset);
            *offset_out = record[0];
            *count_out = record[1];
            *entries_out = (s32)&record[2];
            return;
        }
    }
    *offset_out = 0;
    *count_out = 0;
    *entries_out = 0;
}
