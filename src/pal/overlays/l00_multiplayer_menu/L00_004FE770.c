/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 data[0x28];
} MenuIndexedRecord;

typedef struct {
    u8 pad[0xB8];
    s32 fB8;
} MenuQueryState;

typedef struct {
    u8 pad00[0x38];
    s32 f38;
    u8 pad3C[0x18];
    MenuQueryState *state;
} MenuQuery;

extern MenuIndexedRecord D_004990D0[];

MenuIndexedRecord *func_L00_004FE770(u32 index)
{
    if (index < 0x23)
        return &D_004990D0[0x22 - index];
    return NULL;
}

s32 func_L00_004FE7A8(MenuQuery *object)
{
    if (object->f38 == 0xF1)
        return 0;
    return object->state->fB8;
}
