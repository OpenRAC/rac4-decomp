/*
 * Native NTSC-U match; held for PAL binding verification. The PAL callback
 * slot D_0021DB94 still lacks an independent identity check at 0x0021DC14.
 * Check: python3 tools/check_func.py --version us func_0015B498 nonmatching/core/func_0015B498.c --diff
 */
#include "common.h"

extern u8 D_00172160[];
extern s32 D_002120F4[];
extern void (*D_0021DB94)(void);
extern void func_0015F4A0(void);
extern void func_01EC9730(s32 *, s32);

/* Refreshes the active handle and notifies the registered callback. */
void func_0015B498(void)
{
    u8 *state = D_00172160;
    void (*callback)(void);
    u8 *updated;
    s32 handle;

    handle = *(s32 *)(state + 0x10);
    D_002120F4[0] = handle;
    if (*(s32 *)(state + 0x258) == 1) {
        state[0x250] = 1;
        *(s32 *)(state + 0x254) = handle;
        func_0015F4A0();
    } else {
        state[0x250] = 0;
        func_01EC9730((s32 *)(state + 0x254), *(s32 *)(state + 8));
        if (*(s32 *)(state + 0x10) == *(s32 *)(state + 0x254)) {
            state[0x250] = 1;
            func_0015F4A0();
        }
    }

    updated = D_00172160;
    callback = D_0021DB94;
    *(s32 *)(updated + 0x220) = *(s32 *)(updated + 0x218);
    if (callback != 0)
        callback();
}
