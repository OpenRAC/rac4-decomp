/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type2 {
    u8 pad0[0x8];
    s32 f8;
    u8 pad1[0x20 - 0xC];
} Type2;

typedef struct Type1 {
    u8 pad0[0x78];
    s32 f78;
    u8 pad1[0xB8 - 0x7C];
    s32 fB8;
    u8 pad2[0xCC - 0xBC];
    s32 fCC;
    Type2 *fD0;
    u8 pad3[0xE4 - 0xD4];
    s32 fE4;
    s32 fE8;
    u8 pad4[0x178 - 0xEC];
    s32 f178;
    s32 f17C;
} Type1;

extern s32 func_01F02B38(void *list, void *out);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019DC20[];

/* Returns the current entry's value: f78 when f178 is set without f17C, else the indexed or looked-up record's f8, reporting a bad index or a missing record. */
s32 func_01F02FB0(Type1 *arg0) {
    Type2 *rec = 0;
    Type2 *p;
    s32 idx;

    if (arg0->f178 != 0 && arg0->f17C == 0) {
        return arg0->f78;
    }
    if (arg0->fE4 == -1) {
        idx = arg0->fE8;
        if (arg0->fB8 < idx || idx < 0) {
            assert_fail(D_0019DC20, 0x643);
            return 0;
        }
        p = (Type2 *)((idx << 5) + (s32)arg0->fD0);
    } else {
        if (arg0->fCC == 0) {
            return 0;
        }
        func_01F02B38(arg0, &rec);
        p = rec;
        if (p == 0) {
            assert_fail(D_0019DC20, 0x658);
            return 0;
        }
    }
    return p->f8;
}
