/* cflags: @ee296 -O2 -G0 */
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

extern PalTransformTable dnas_block_info_second_table_mp __attribute__((section(".sdata")));

/* Looks up the record for key in a table of {key, offset} pairs and returns its two words and
   the address of the data after them; all three are 0 when key is 0 or not found. */
void dnas_block_info_mp_2(u32 key, s32 *origin, s32 *count, s32 *payload)
{
    PalTransformTable *table;
    u32 zero = 0;
    s32 offset;
    s32 i;
    s32 *record = NULL;
    PalTransformTable *index;
    if (key > zero) {
        table = &dnas_block_info_second_table_mp;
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
            *origin = record[0];
            *count = record[1];
            *payload = (s32)&record[2];
            return;
        }
    }
    *origin = 0;
    *count = 0;
    *payload = 0;
}
