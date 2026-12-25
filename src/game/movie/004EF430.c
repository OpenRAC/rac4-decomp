#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 D_221EAC;
extern s32 D_221EB0;
extern s32 D_221EA8;
extern s32 D_221EB4;
extern s32 D_221EB8;
extern s32 D_221EBC;
extern s32 D_221EC0;
s32 D_221EC4 = 0;
extern s32 D_221EC8;
extern s32 D_221ECC;
extern s32 D_221ED0;
extern s32 D_221ED4;
extern s32 D_221ED8;
s32 D_221EE8 = 0;
extern u8 D_22597F[1];
extern void read_buffer_init();
extern void func_00142090();
extern s32 video_dec_create(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_004EF6D0();
extern void func_004F1BF0();
extern void movie_video_callback();
extern void movie_audio_callback();
extern void func_004F2268();
extern void func_004F1E38();
extern s32 func_0045CE88();
extern s32 func_001269A0();
extern void start_thread_clean_context();
extern void func_004F0A70();
extern void sceGsSyncVCallback();
extern void func_004F03D0();
extern s32 func_001268B0();
extern void func_004F05C0();
extern void func_00127738();

typedef struct { s32 f0; void *f4; s32 f8; s32 fC; void *f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 pad[3]; } S_004EF430;

/* Sets up the movie player: enables DMA, creates the video and audio decoders and their buffers,
   registers the stream callbacks, starts the decode thread and installs the vertical blank and
   DMA handlers. */
void func_004EF430(s32 file_sector, s32 file_size, s32 audio_channel) {
    S_004EF430 thread_params;
    s32 id;
    *(volatile u32 *)0x1000E000 |= 3;
    *(volatile u32 *)0x1000E010 = 4;
    read_buffer_init(D_221EBC);
    func_00142090();
    video_dec_create(D_221ED4, D_221EB8, 0xEC800, D_221EC4, D_221EB4, 0x100, D_221ECC, 0x200);
    func_004EF6D0(D_221ED8, D_221EC0, 0xC000, 3);
    func_004F1BF0(D_221ED4, 0, 0, movie_video_callback, D_221EBC);
    func_004F1BF0(D_221ED4, 3, audio_channel, movie_audio_callback, D_221EBC);
    func_004F2268(D_221EA8, (D_221EAC & 0xFFFFFFF) | 0x20000000, D_221EB0, 2);
    thread_params.f4 = func_004F1E38;
    thread_params.f8 = D_221EC8;
    thread_params.fC = 0x4000;
    thread_params.f14 = func_0045CE88();
    thread_params.f10 = D_22597F;
    thread_params.f20 = 0;
    id = func_001269A0(&thread_params);
    D_221EE8 = id;
    start_thread_clean_context(id, D_221ED4);
    func_004F0A70(D_221ED0, file_sector, file_size);
    sceGsSyncVCallback(func_004F03D0);
    id = func_001268B0(2, func_004F05C0, 0);
    *(s32 *)(D_221ED4 + 0xB0) = id;
    func_00127738(2);
}
