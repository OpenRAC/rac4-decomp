/* SIZE ours 360 / disc 348.
 * An extra saved register holds the shared state base across the poll loop; the loop and callback blocks use different registers.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004399A0 nonmatching/game/func_004399A0.c --diff
 */
#include "common.h"

typedef struct {
    union {
        s32 word;
        s8 state;
    } f0;
    u8 rest[0xC];
} Type1;

typedef struct {
    u32 flags;
    s16 pending[2];
    u8 pad8[0xC];
    Type1 slots[3];
} Type2;

extern Type2 D_0020B9C0;
extern s32 D_001D2290[];
extern void func_00439B28(void);
extern void func_004535E0(s32);
extern void func_004397E0(void *, s64);
extern void func_001585C8(s32, void (*)(void *, s64), Type1 *);

void func_004399A0(void)
{
    s32 i;
    s32 attempts;
    s32 pending;
    Type1 *slot;

    if (!(D_0020B9C0.flags & 1))
        return;

    slot = D_0020B9C0.slots;
    for (i = 2; i >= 0; i--, slot++) {
        if (slot->f0.state != 0)
            slot->f0.state = 1;
    }
    D_0020B9C0.pending[0] = -1;
    D_0020B9C0.pending[1] = -1;

    attempts = 120;
    do {
        pending = 0;
        func_00439B28();
        func_004535E0(10000);
        slot = D_0020B9C0.slots;
        for (i = 2; i >= 0; i--, slot++) {
            if (slot->f0.state != 0)
                pending = 1;
        }
        if (!pending)
            break;
    } while (--attempts != -1);

    if (attempts == 0) {
        slot = D_0020B9C0.slots;
        for (i = 2; i >= 0; i--, slot++) {
            if (slot->f0.state != 0) {
                s32 index = (s32)((u32)slot->f0.word << 20) >> 28;
                func_001585C8(D_001D2290[index], func_004397E0, slot);
            }
        }
        func_00439B28();
        func_004535E0(10000);
        func_00439B28();
    }
}
