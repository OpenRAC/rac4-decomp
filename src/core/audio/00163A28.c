#include "common.h"
#include "names/core.h"

extern void func_00158598(s32 arg0);
extern void snd_send_sync_command_4a(void);
extern void func_001582A8(s32, s32, void *, u64);
extern void func_00163960();
extern u8 D_1C2040[];
extern u8 D_1D2200[];

/* Stops the current sound stream and starts loading the one named by the first word of the
   record from the table; the handle is written by the completion callback. Returns 1. */
s32 func_00163A28(s32 *step) {
    u8 *sound_state;
    u8 *base;
    s32 (*table)[2];
    s32 t0;

    sound_state = D_1D2200;
    func_00158598(*(s32 *)(sound_state + 0x9C));
    snd_send_sync_command_4a();
    *(u8 **)(step + 1) = sound_state + 0x9C;
    *(u32 *)(sound_state + 0x9C) = 0xFFFFFFFFU;
    base = D_1C2040;
    base += 0x8000;
    t0 = *(s32 *)(base + 0x4BB4);
    table = (s32 (*)[2])(base + 0x5410);
    func_001582A8(table[step[0]][0] + t0, 0, (void *)func_00163960, (u64)((u64)((s64)(s32)step << 0x20) >> 0x20));
    return 1;
}
