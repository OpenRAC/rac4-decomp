/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F7968. */
#include "common.h"

typedef struct {
    u32 key;
    s32 offset;
} PalTransformIndex;

typedef struct {
    s32 count;
    PalTransformIndex index[0];
} PalTransformTable;

extern PalTransformTable D_L00_00565790 __attribute__((section(".sdata")));

void func_L00_0055CF98(u32 key, s32 *out0, s32 *out1, s32 *out2)
{
    PalTransformTable *table;
    u32 zero = 0;
    s32 offset;
    s32 i;
    s32 *record = NULL;
    PalTransformTable *index;
    if (key > zero) {
        table = &D_L00_00565790;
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
            *out0 = record[0];
            *out1 = record[1];
            *out2 = (s32)&record[2];
            return;
        }
    }
    *out0 = 0;
    *out1 = 0;
    *out2 = 0;
}
