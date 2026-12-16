/* cflags: @ee296 -Os -G0 */
/* PAL SCES_532.85 near miss. BYTES 32/224 (9 words differ).
 * First differing words at +0x8, +0xC, +0x10, +0x18.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01F084C8 nonmatching/pal/net/func_01F084C8.c --diff
 */
#include "common.h"
typedef struct { s32 state, pad, ptr, rest[3]; } Slot;
typedef struct { u8 *vt; u8 pad[0x8B8C]; Slot slots[2]; s32 unknown; u8 tail[4]; } Obj;
extern u8 D_00170FB0[];
extern void func_01F08888(s32);
extern s32 func_01EEE13C(void);
extern s32 func_01EF0550(s32, s32);
extern void func_01EF0B14(s32, s32);
extern void func_01EE9E54(void *, s32);
extern void func_01F08498(void *);
void func_01F084C8(Obj *p, s32 flags)
{
    s32 i;
    p->vt = D_00170FB0;
    func_01F08888((s32)p);
    for (i = 0; i < 2; i++) {
        if (p->slots[i].ptr) {
            func_01EF0550(func_01EEE13C(), p->slots[i].ptr);
            p->slots[i].ptr = 0;
            p->slots[i].state = 0;
        }
    }
    func_01EF0B14((s32)p + 0x8BC4, 2);
    func_01EE9E54((u8 *)p + 0xB8, 2);
    if (flags & 1) func_01F08498(p);
}
