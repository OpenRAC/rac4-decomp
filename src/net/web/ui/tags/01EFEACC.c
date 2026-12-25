/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    char _p4[0x7C];
    void **f80;
} Type1;
extern void assert_fail(void *, s32);
extern char D_0019D9E8[];
/* Only asserts that the form has a drawer and data; probably its draw method, which shows
   nothing. */
void func_01EFEACC(Type1 *form) {
    if (*form->f80 == NULL) {
        assert_fail(D_0019D9E8, 0xB0);
    }
    if (form->f0 == 0) {
        assert_fail(D_0019D9E8, 0xB1);
    }
}
