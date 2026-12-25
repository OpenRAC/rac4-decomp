#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void *libc_memset(void *, s32, u32);
extern void func_001631D8(void);
extern s32 voice_player_sounds[10];
extern u8 D_0021B350[6][320];
extern u8 D_00213130[16][0x780];
extern s32 D_0021E128;
extern s32 D_0021E0E4;

s32 D_0021E0E0 = 0;
s32 D_0021E100 = 0x780;
s32 D_0021E104 = 0;
s32 D_0021E108 = 0;
s32 D_0021E10C = 0x140;
s32 D_0021E110 = 0;
s32 D_0021E114 = 0;

/* Resets the voice chat buffers: forgets every player's playing sound, clears the decode buffer
   and the playback ring and rewinds all the positions. */
void voice_buffers_reset(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        voice_player_sounds[i] = -1;
    }
    func_001631D8();
    libc_memset(D_0021B350, 0, sizeof(D_0021B350));
    D_0021E128 = 6;
    D_0021E110 = 0;
    D_0021E114 = 0;
    D_0021E104 = 0;
    D_0021E108 = 0;
    for (i = 0; i < 16; i++) {
        libc_memset(D_00213130[i], 0, sizeof(D_00213130[i]));
    }
    D_0021E10C = 0x140;
    D_0021E100 = 0x780;
    D_0021E0E0 = 0;
    D_0021E0E4 = 0;
}
