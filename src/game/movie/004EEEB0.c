/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gfx_build_frame_blit(s32, s32);
extern s32 func_004EF078(s32, s32, s32);
extern void func_004EF430(s32, s32, s32);
extern void movie_player_shutdown(void);

extern s32 D_0021DAD8;
extern s32 D_00221EA8;
extern s32 D_00221EAC;
extern s32 D_00221EB0;
extern s32 D_00221EB4;
extern s32 D_00221EB8;
extern s32 D_00221EBC;
extern s32 D_00221EC0;
extern s32 D_00221EC4;
extern s32 D_00221EC8;
extern s32 D_00221ECC;
extern s32 D_00221ED0;
extern s32 video_decoder;
extern s32 D_00221ED8;
extern s32 D_00221EE0[];

/* Allocates all movie buffers with the given allocator, sets up the player, plays the movie and
   shuts the player down. Returns the result of the playback. */
s32 func_004EEEB0(s32 file_sector, s32 file_size, s32 (*alloc)(s32, s32), s32 audio_channel, s32 blit_flag)
{
    s32 i;
    s32 skipped;
    s32 flag;

    D_00221EB8 = alloc(0xEC800, 0x40);
    D_00221ED0 = alloc(0xC, 0x40);
    D_00221EA8 = alloc(0x14, 0x40);
    D_00221ED8 = alloc(0x68, 0x40);
    video_decoder = alloc(0xB8, 0x40);
    D_00221EB4 = alloc(0x1010, 0x40);
    D_00221ECC = alloc(0x3000, 0x40);
    for (i = 0; i < 2; i++) {
        D_00221EE0[i] = alloc(0x4000, 0x80);
    }
    D_00221EC8 = alloc(0x4000, 0x40);
    D_00221EC0 = alloc(0xC000, 0x40);
    D_00221EBC = alloc(0x5000C, 0x40);
    D_00221EB0 = alloc(0x4FC80, 0x40);
    D_00221EC4 = alloc(0x80000, 0x40);
    D_00221EAC = alloc(0x1A0000, 0x40);
    flag = blit_flag != 0;
    gfx_build_frame_blit(flag, flag);
    func_004EF430(file_sector, file_size, audio_channel);
    skipped = func_004EF078(video_decoder, D_00221EBC, D_00221ED0);
    movie_player_shutdown();
    D_0021DAD8 &= ~0x80;
    return skipped;
}
