/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0xB4];
    s32 fB4;
    s32 fB8;
};
struct Type1 {
    char _p0[0x5B10];
    s32 f5B10;
};

void func_01EE68FC(void *, s32, s32);
void assert_fail(void *, s32);
extern s32 D_0019E018[];

/* Runs the action at +0xB4 once, marking +0xB8, unless the state is flagged at +0x5B10. */
void func_01F03ED0(Type2 *self, Type1 *state) {
    if (state == NULL) {
        assert_fail(D_0019E018, 0x40);
    }
    if ((state->f5B10 == 0) && (self->fB8 == 0)) {
        func_01EE68FC(state, self->fB4, 0);
        self->fB8 = 1;
    }
}
