/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 func_01EC4898(void *, s32);
extern s32 func_01EC51F8(u32);
extern void *func_01EC5280(void);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad[0x94];
    s32 unkA0;
    s32 (*unkA4)(s32, s32, s32, s32, s32);
} S;

s32 func_01EC47A8(s32 arg0, s32 arg1) {
    S *p;
    s32 r;

    p = func_01EC5280();
    if (p == 0) {
        return 2;
    }
    r = func_01EC4898(p, arg1);
    if (r != 0 && arg1 != 0) {
        if (p->unk8 == 2 || p->unk8 == 4 || p->unk8 == 3 ||
            p->unk8 == 5 || p->unk8 == 6 || p->unk8 == 7 ||
            p->unk8 == 9 || p->unk8 == 0xA || p->unk8 == 0xC) {
            if (p->unkA4 != 0) {
                s32 v = p->unk0;
                p->unkA4(p->unkA0, 0, 0, 0, 1);
                if (func_01EC51F8(v) == 0) {
                    return 0xCB23;
                }
            }
            p->unk8 = 0xB;
        }
    }
    return r;
}
