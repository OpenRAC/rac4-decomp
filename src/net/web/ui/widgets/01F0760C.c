/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x264];
    void *f264;
};

void func_01F07720(void *);
extern s32 D_00170E68[];

/* Destructor: sets the virtual table at +0x264 and frees the object when bit 0 of flag is set. */
void func_01F0760C(Type1 *self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    self->f264 = D_00170E68;
    if (temp_a1 != 0) {
        func_01F07720(self);
    }
}
