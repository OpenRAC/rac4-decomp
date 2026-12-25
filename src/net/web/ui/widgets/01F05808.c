/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(char *arg0, s32 arg1);
extern s32 D_0019E200[];

typedef struct Type1 { char _p0[0xC0]; s32 fC0[1]; char _pC4[0x18C]; s32 f250; s32 f254; s32 f258; } Type1;

/* Bounds-checks the index and returns the table entry at 0xC0 + idx * 4. */
s32 func_01F05808(Type1 *arg0, s32 arg1) {
    if (arg0->f258 == 0) {
        return 0;
    }
    if (arg0->f250 >= 0x65) {
        assert_fail((char *)D_0019E200, 0x180);
    }
    if (arg0->f258 > arg0->f250) {
        assert_fail((char *)D_0019E200, 0x181);
    }
    if (arg1 < 0 || arg1 >= arg0->f258) {
        assert_fail((char *)D_0019E200, 0x182);
    }
    if (arg0->fC0[arg1] == 0) {
        assert_fail((char *)D_0019E200, 0x183);
    }
    return arg0->fC0[arg1];
}
