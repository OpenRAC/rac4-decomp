#include "common.h"
#include "names/resident_data.h"

// Calls the two helpers, clears the two counters and the word at 0x10, and re-arms the timer at 0x1CC once it has run out.
extern void *func_004A2358(void);
extern void func_00501498(s32 *arg0);
extern s32 func_00505C90(s32 arg0);
extern u8 memcard_state[];

s32 D_0021F670 = 0;
s32 D_0021F674 = 0;

/* Opens the screen from func_004A2358, resets two counters and re-queues a memory card request
   when none is pending. */
void func_004A23C0(void) {
    u8 *card;

    func_00501498(func_004A2358());
    func_00505C90((s32)func_004A2358());
    D_0021F670 = 0;
    D_0021F674 = 0;
    card = memcard_state;
    *(s32 *)(card + 0x10) = 0;
    if (*(s32 *)(card + 0x1CC) < 0) {
        *(s32 *)(card + 0x1D0) = 0;
        *(s32 *)(card + 0x1CC) = 7;
    }
}
