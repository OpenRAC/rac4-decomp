#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type2;

typedef struct {
    u8 pad0[0xD81C];
    s32 fD81C;
    Type2 fD820[1];
} Type1;

extern void snd_queue_command_2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s64 arg11);
extern Type1 D_1C2040[];
extern s32 D_206948[];
extern void func_00489DD8(void);

/* Restarts music track `arg0` on the idle music channel with the given flags and volume; does
   nothing for a negative track or one without a disc location. */
void music_restart_track(s32 track, s32 flags, s32 volume) {
    u8 *stream;
    Type1 *toc;
    s32 offset;
    s64 start;
    s64 end;

    if (track >= 0) {
        stream = (u8 *)D_206948;
        if (*(s32 *)(stream + 0x44) == 0) {
            toc = D_1C2040;
            offset = toc->fD820[track].f0;
            if (offset != 0) {
                *(u32 *)(stream + 0x44) = 0xFFFFFFFFu;
                *(s16 *)(stream + 0x4E) = 1;
                *(s32 *)(stream + 0x58) = 10;
                *(s32 *)(stream + 0x5C) = 0xBB80;
                *(s16 *)(stream + 0x4C) = flags;
                *(s16 *)(stream + 0x48) = track;
                *(s16 *)(stream + 0x4A) = volume;
                *(s16 *)(stream + 0x54) = 0;
                start = offset + toc->fD81C;
                end = toc->fD820[track + 1].f0 + toc->fD81C;
                snd_queue_command_2c(start, end, 0, 0, (s16)volume, 0, 1, 0, 0, 0, (s32)func_00489DD8, (s64)(u32)(stream + 0x44));
            }
        }
    }
}
