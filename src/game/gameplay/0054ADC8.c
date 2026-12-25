/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/gameplay/0054C330.c, with the US names. */
#include "common.h"
typedef struct {
    s32 f0, type, level, total;
} Data;
typedef struct {
    u8 pad[0x21];
    u8 a, b, c, d, e;
    u8 pad26[0x10];
    s16 total;
} State;
extern State D_00171B40;
/* Returns 1 if the player record meets a requirement: for types 1 to 5 the matching counter is
   at least the required amount, and in all cases the 16-bit total is at least the required
   total. */
s32 func_0054ADC8(Data *requirement)
{
    if (requirement->type == 1 && D_00171B40.a < requirement->level)
        return 0;
    if (requirement->type == 2 && D_00171B40.b < requirement->level)
        return 0;
    if (requirement->type == 3 && D_00171B40.c < requirement->level)
        return 0;
    if (requirement->type == 4 && D_00171B40.d < requirement->level)
        return 0;
    if (requirement->type == 5 && D_00171B40.e < requirement->level)
        return 0;
    return D_00171B40.total >= requirement->total;
}
