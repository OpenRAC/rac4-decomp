#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 f1A0;
} Type1;

extern Type1 *D_0021DE54;
extern s32 game_frame_count;
extern s32 D_0021DAF0;
s32 D_00220094 = 0;

/* Counts the frames in a row where the object at D_0021DE54 is idle (flag +0x1A0 clear and the four floats at
 * +0x100..+0x10C zero), then steps the frame counters `game_frame_count` and D_0021DAF0. */
void func_L00_00679650(void)
{
    Type1 *p = D_0021DE54;

    if (p->f1A0 != 0 || p->f108 != 0.0f || p->f10C != 0.0f || p->f100 != 0.0f || p->f104 != 0.0f) {
        D_00220094 = 0;
    } else {
        D_00220094++;
    }
    game_frame_count++;
    D_0021DAF0++;
}
