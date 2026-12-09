/* SIZE ours 500 / disc 508.
 * Packed bitfield updates now use the retail mask sequence. Slot base
 * materialization, the final state branch and loop scheduling still differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00439B28 nonmatching/game/func_00439B28.c --diff
 */
#include "common.h"

typedef struct {
    union {
        s32 word;
        s8 state;
        struct {
            signed state:8;
            unsigned pad:4;
            signed request:16;
            signed owner:4;
        } fields;
    } f0;
    s32 f4;
    u8 rest[8];
} Type1;

typedef struct {
    u32 flags;
    s16 pending[2];
    u8 pad8[0xC];
    Type1 slots[3];
} Type2;

extern Type2 D_0020B9C0;
extern s16 D_0020B9C4[];
extern Type1 D_0020B9D4[];
extern void func_00157F98(void);
extern void func_004395C0(Type1 *);
extern void func_004396F0(void *, s64);
extern void func_001598F8(s32, s32, s32, s32, s32, s32, s32, s32, s64);

void func_00439B28(void)
{
    s32 i;
    s32 j;
    Type1 *slot;

    if (!(D_0020B9C0.flags & 1))
        return;

    func_00157F98();
    {
        s32 remaining = 2;
        Type1 *scan = D_0020B9D4;
        do {
            func_004395C0(scan);
            ++scan;
            --remaining;
        } while (remaining >= 0);
    }

    for (i = 0; i < 2; i++) {
        Type1 *available = NULL;
        Type1 *active = NULL;

        if (D_0020B9C4[i] == -1)
            continue;

        slot = D_0020B9D4;
        for (j = 2; j >= 0; j--, slot++) {
            if (available == NULL && slot->f0.state == 0) {
                available = slot;
            } else if (active == NULL && slot->f0.word >> 28 == i &&
                       slot->f0.state == 5) {
                active = slot;
            }
        }

        if (available != NULL) {
            available->f0.fields.request = D_0020B9C4[i];
            available->f0.fields.owner = i;
            func_001598F8(0xBFE87362, 12, available->f0.fields.request,
                          (s32)((u32)available->f0.word << 20) >> 28, 0, 0, 0,
                          (s32)func_004396F0, (s64)(s32)available);
            available->f0.state = 4;
            D_0020B9C4[i] = -1;
        }
        if (active != NULL) {
            if (available == NULL)
                active->f0.state = 2;
            else
                active->f0.state = 1;
            active->f4 = 30;
        }
    }

    {
        s32 remaining = 2;
        Type1 *scan = D_0020B9D4;
        do {
            func_004395C0(scan);
            ++scan;
            --remaining;
        } while (remaining >= 0);
    }
}
