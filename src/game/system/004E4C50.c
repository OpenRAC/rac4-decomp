/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef void (*Type1)(void *, f32);
extern s32 voice_streams_stop_all(void *, s32, s32, Type1, void *);
extern void func_004394A8(s32);
extern void sound_voices_reset(void);
extern void func_00489368(void);
extern void func_004E0858(void);
extern s32 func_00157F98(void);
extern s32 sce_gs_sync_v(s32);
extern char D_002214D0[];

/* Flush active work and optionally wait for the transfer engine to finish. */
void func_004E4C50(s32 wait)
{
    voice_streams_stop_all(D_002214D0, 1, 300, 0, 0);
    func_004394A8(1);
    sound_voices_reset();
    func_00489368();
    func_004E0858();
    if (wait) {
        while (func_00157F98())
            sce_gs_sync_v(0);
    }
}
