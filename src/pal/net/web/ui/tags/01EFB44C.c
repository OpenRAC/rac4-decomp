/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type2 Type2;
struct Type2 {
    s16 f0;
    s16 f2;
    u16 f4;
    u8 pad6[0x6];
};

typedef struct Type1 Type1;
struct Type1 {
    u8 pad0[0xBC];
    s32 fBC;
    u8 padC0[0x58];
    Type2 *f118;
};

extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019D2C0[];

/* Finds the range entry holding pos and returns its index field, clamped to the entry count. */
s32 func_01EFB44C(Type1 *arg0, s32 arg1, s32 pos) {
    s32 i;

    for (i = 0; i < arg0->fBC; i++) {
        if (arg0->f118[i].f0 <= pos && pos <= arg0->f118[i].f2) {
            if (arg0->f118[i].f4 > arg0->fBC - 1) {
                arg0->f118[i].f4 = arg0->fBC - 1;
            }
            return arg0->f118[i].f4;
        }
    }
    assert_fail(D_0019D2C0, 0x742);
    return 0;
}
