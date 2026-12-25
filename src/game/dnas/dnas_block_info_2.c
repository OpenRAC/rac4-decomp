/* cflags: @ee296 -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F7968. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u32 key;
    s32 offset;
} PalTransformIndex;

typedef struct {
    s32 count;
    PalTransformIndex index[0];
} PalTransformTable;

extern PalTransformTable dnas_block_table_2 __attribute__((section(".sdata")));

/* Finds key in the second block table and returns the record's two header words and the address
   of its data; all three are zero when the key is absent or 0. */
void dnas_block_info_2(u32 key, s32 *origin_out, s32 *count_out, s32 *payload_out)
{
    PalTransformTable *table;
    u32 zero = 0;
    s32 offset;
    s32 i;
    s32 *record = NULL;
    PalTransformTable *index;
    if (key > zero) {
        table = &dnas_block_table_2;
        if (table == NULL) {
            table = NULL;
        }
        offset = -1;
        index = table;
        for (i = 0; i < index->count; i++) {
            if ((table->index[i].key >> 1) == key) {
                offset = table->index[i].offset;
                break;
            }
        }
        if (offset >= 0) {
            record = (s32 *)index;
            record = (s32 *)&((PalTransformTable *)record)->index[((PalTransformTable *)record)->count];
            record = (s32 *)((u8 *)record + offset);
            *origin_out = record[0];
            *count_out = record[1];
            *payload_out = (s32)&record[2];
            return;
        }
    }
    *origin_out = 0;
    *count_out = 0;
    *payload_out = 0;
}
