#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 snd_send_sync_command_4a();
extern void func_001582A8(s32, s32, void (*)(s32, s64), u64);
extern void snd_store_result_callback(s32, s64);
extern s32 D_001C2040[];
extern u32 D_001D2200[];

/* Waits for the synchronous sound command 0x4A, marks a result slot as pending (-1) and starts
   an asynchronous sound request whose result goes into that slot. */
void func_00488E18(void)
{
    s32 *p;

    snd_send_sync_command_4a();
    p = D_001C2040;
    p += 0x2000;
    D_001D2200[39] = 0xFFFFFFFFu;
    func_001582A8(p[0x12F4] + p[0x12ED], 0, snd_store_result_callback,
                  (u64)(u32)&D_001D2200[39]);
}
