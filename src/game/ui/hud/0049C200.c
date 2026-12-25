#include "common.h"

typedef struct {
    u8 pad00[0x24];
    u8 flag24;
    u8 pad25[0xF];
} Record;

extern Record D_00306F2C[];
extern u8 D_003070D8[];

/* Marks a box as to be shown. */
void func_0049C200(s32 context, s32 box_index)
{
    Record *box;

    if (context == 4) {
        box = &D_00306F2C[box_index];
    } else {
        box = (Record *)(D_003070D8 + (context << 9)) + box_index;
    }
    box->flag24 = 1;
}
