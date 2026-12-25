/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern s32 web_get_heap(void);
extern s32 func_01EF04A4(s32, s32, s32, s32, s32);
extern void func_01F030DC(void *arg0);
extern void assert_fail(const char *, s32);
extern char D_0019DC20[];

typedef struct Type1 {
    u8 pad0[0xB4];
    s32 fB4;
    u8 pad1[0x38];
    s32 fF0;
} Type1;

/* Allocates a block sized by arg0->fB4 words, stores it at fF0, reports failure when it is NULL, then calls func_01F030DC. */
void func_01F0306C(Type1 *arg0) {
    s32 v = func_01EF04A4(web_get_heap(), arg0->fB4 << 2, 0, 0x665, (s32)D_0019DC20);

    arg0->fF0 = v;
    if (v == 0) {
        assert_fail(D_0019DC20, 0x668);
    }
    func_01F030DC(arg0);
}
