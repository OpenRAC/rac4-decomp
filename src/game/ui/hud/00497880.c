#include "common.h"

typedef struct {
    u8 pad00[0x20];
    f32 x;
    f32 y;
    u8 pad28[0x54 - 0x28];
} OffsetRecord;

extern OffsetRecord D_002F32B8[];

/* Gives the x and y offsets of one of the four records, or zeros for any other index. */
void func_00497880(s32 index, f32 *x, f32 *y)
{
    if ((u32)index < 4) {
        *x = D_002F32B8[index].x;
        *y = D_002F32B8[index].y;
    } else {
        *x = 0.0f;
        *y = 0.0f;
    }
}
