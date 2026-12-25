#include "common.h"

extern char D_00306F2C[];
extern char D_003070D8[];

/* Marks a box as to be hidden. */
void func_0049C248(s32 context, s32 box_index)
{
    char *box = context == 4 ? box_index * 52 + D_00306F2C
                     : (context << 9) + D_003070D8 + box_index * 52;
    box[0x24] = 0;
}
