#include "common.h"

typedef struct Room {
    s32 x0;
    u8 pad4[0x7B9 - 0x4];
    u8 x7B9;
} Room;

extern Room D_001E0DF8;

/* Invert the sign of the first word of the roster. */
void func_L00_0073F158(void)
{
    D_001E0DF8.x0 = (s32)(0U - (u32)D_001E0DF8.x0);
}
