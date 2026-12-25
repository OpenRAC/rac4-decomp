#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x1041C];
    s32 f1041C;
};

s32 func_01EF0430();
extern s32 D_004C1FB8_[];
#define D_004C1FB8 (D_004C1FB8_[0])

/* Constructs the base object, installs the method table D_004C1FB8 at +0x1041C and returns it. */
void *func_L00_0077DEC0(Type1 *self) {
    func_01EF0430();
    self->f1041C = &D_004C1FB8;
    return self;
}
