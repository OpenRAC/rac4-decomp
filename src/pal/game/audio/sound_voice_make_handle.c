#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

u16 D_0021FD74 = 0;
extern u8 sound_system[];

s32 sound_voice_make_handle(s32 arg0) {
    u16 value0;
    u8 *ptr1;

    if (arg0 == -1) {
        return -1;
    }
    value0 = D_0021FD74;
    D_0021FD74 = (value0 + 1);
    ptr1 = ((s32)((u32)(arg0) << 7) + sound_system);
    *(u16 *)(ptr1 + 0x318) = value0;
    D_0021FD74 = (s32)((u32)(D_0021FD74) % (u32)(0x3FF));
    return ((s32)((u32)((arg0 | (s32)((u32)(value0) << 6))) << 16) >> 16);
}
