/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
};

extern s32 D_00170E78_[];
#define D_00170E78 (D_00170E78_[0])

/* Clears +0x4 and sets the virtual table D_00170E78. */
void func_01F07750(Type1 *self) {
    self->f4 = 0;
    self->f0 = &D_00170E78;
}
