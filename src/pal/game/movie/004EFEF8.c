/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 D_00221FA8;
extern s32 D_00221FAC;
extern s32 D_00221FB0;
extern s32 D_00221FB4;
extern s32 D_00221FB8;
extern s32 D_00221FBC;
extern s32 D_00221FC0;
extern s32 D_00221FC4;
extern s32 D_00221FC8;
extern s32 D_00221FCC;
extern s32 D_00221FD0;
extern s32 video_decoder;
extern s32 D_00221FD8;
extern s32 D_00221FE0[];
extern s32 D_0021DB58;

void gfx_build_frame_blit(s32, s32);
void snd_send_sync_command_4a(void);
s32 func_00159718(void);
void func_004F0498(s32, s32, s32);
s32 func_004F00E0(s32, s32, s32);
void movie_player_shutdown(void);

/* Allocates all movie buffers with the given allocator, sets up the player, plays the movie and
   shuts the player down. Returns the result of the playback. */
s32 func_004EFEF8(s32 a0, s32 a1, s32 (*alloc)(s32, s32), s32 a3, s32 a4) {
    s32 i;
    s32 r;

    D_00221FB8 = alloc(0xEC800, 0x40);
    D_00221FD0 = alloc(0xC, 0x40);
    D_00221FA8 = alloc(0x14, 0x40);
    D_00221FD8 = alloc(0x68, 0x40);
    video_decoder = alloc(0xB8, 0x40);
    D_00221FB4 = alloc(0x1010, 0x40);
    D_00221FCC = alloc(0x3000, 0x40);
    for (i = 0; i < 2; i++) {
        D_00221FE0[i] = alloc(0x4000, 0x80);
    }
    r = 0;
    D_00221FC8 = alloc(0x4000, 0x40);
    D_00221FC0 = alloc(0xC000, 0x40);
    D_00221FBC = alloc(0x5000C, 0x40);
    D_00221FB0 = alloc(0x4FC80, 0x40);
    D_00221FC4 = alloc(0x80000, 0x40);
    D_00221FAC = alloc(0x1A0000, 0x40);
    gfx_build_frame_blit(a4 != 0, a4 != 0);
    snd_send_sync_command_4a();
    if (func_00159718() > 0x2000) {
        func_004F0498(a0, a1, a3);
        r = func_004F00E0(video_decoder, D_00221FBC, D_00221FD0);
        movie_player_shutdown();
    }
    D_0021DB58 &= ~0x80;
    return r;
}
