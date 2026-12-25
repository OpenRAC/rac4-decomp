#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, u32);
extern void func_001631D8(void);
extern s32 voice_player_sounds[10];
extern u8 D_0021B2D0[6][320];
extern u8 D_002130B0[16][0x780];
extern s32 D_0021E0A0;
extern s32 D_0021E05C;

s32 D_0021E058 = 0;
s32 D_0021E078 = 0x780;
s32 D_0021E07C = 0;
s32 D_0021E080 = 0;
s32 D_0021E084 = 0x140;
s32 D_0021E088 = 0;
s32 D_0021E08C = 0;

/* Resets the voice chat buffers: forgets every player's playing sound, clears the decode buffer
   and the playback ring and rewinds all the positions. */
void voice_buffers_reset(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        voice_player_sounds[i] = -1;
    }
    func_001631D8();
    libc_memset(D_0021B2D0, 0, sizeof(D_0021B2D0));
    D_0021E0A0 = 6;
    D_0021E088 = 0;
    D_0021E08C = 0;
    D_0021E07C = 0;
    D_0021E080 = 0;
    for (i = 0; i < 16; i++) {
        libc_memset(D_002130B0[i], 0, sizeof(D_002130B0[i]));
    }
    D_0021E084 = 0x140;
    D_0021E078 = 0x780;
    D_0021E058 = 0;
    D_0021E05C = 0;
}
