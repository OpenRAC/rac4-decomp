#include "common.h"

typedef struct {
    u32 unk00;
    s32 value;
    u8 pad08[0x34];
} Record;

extern Record D_00306DC0[];

/* Returns the current menu page of a context. */
s32 func_0049B120(s32 context)
{
    return D_00306DC0[context].value;
}
