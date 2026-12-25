/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(char *msg, s32 line);
extern s32 func_01EF370C(s32 size);
extern void func_01EF2700(void *p, s32 a, s32 b);
extern char D_0019C680[];

/* Factory creation: allocates a 0x14C-byte widget, constructs it from the element and stores it
   through the third argument. */
void func_01EF2B9C(s32 a0, s32 element, s32 a2, s32 parent, s32 context, s32 a5)
{
    s32 *out = (s32 *)a2;
    void *p;

    if (parent == 0) {
        assert_fail(D_0019C680, 0x1B);
    }
    p = (void *)func_01EF370C(0x14C);
    func_01EF2700(p, element, context);
    *out = (s32)p;
}
