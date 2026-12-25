#include "common.h"
#include "names/core.h"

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
extern Type1 D_0020B9D4[];
extern s32 D_001D2290[];
extern void func_00439B28(void);
extern void func_004535E0(s32);
extern void func_004397E0(s32, s64);
extern void snd_queue_command_06(s32, s32, s32);

/* Poll pending state slots and dispatch the reset callbacks. */
void func_004399A0(void)
{
    s32 i;
    s32 attempts;
    s32 pending;
    Type1 *pollbase;
    Type2 *state;

    if (!(D_0020B9C0.flags & 1))
        return;

    {
        s8 one = 1;
        for (i = 2; i >= 0; --i)
            if (D_0020B9D4[2 - i].f0.state)
                D_0020B9D4[2 - i].f0.state = one;
    }
    state = &D_0020B9C0;
    state->pending[0] = -1;
    pollbase = state->slots;
    state->pending[1] = -1;
    attempts = 120;
    do {
        Type1 *slot;
        pending = 0;
        func_00439B28();
        func_004535E0(10000);
        for (i = 2, slot = pollbase; i >= 0; --i)
            pending = (slot++->f0.state != 0) ? 1 : pending;
        if (!pending)
            break;
    } while (--attempts != -1);

    if (attempts == 0) {
        for (i = 0; i < 3; i++) {
            Type1 *slot = &D_0020B9D4[i];
            if (slot->f0.state) {
                s32 index = (s32)((u32)slot->f0.word << 20) >> 28;
                snd_queue_command_06(D_001D2290[index], (s32)func_004397E0, (s32)slot);
            }
        }
        func_00439B28();
        func_004535E0(10000);
        func_00439B28();
    }
}
