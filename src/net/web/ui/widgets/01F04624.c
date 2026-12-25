/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB0];
    void *fB0;
};

void func_01EF3748(void *);
extern s32 D_0016FF60[];

/* Destructor: restores the base virtual table and frees the object when bit 0 of flag is set. */
void func_01F04624(Type1 *self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    self->fB0 = D_0016FF60;
    if (temp_a1 != 0) {
        func_01EF3748(self);
    }
}
