#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
    char _p8[0x20];
    s32 f28;
    s32 f2C;
};

s32 func_004EE6E8(void *, s32);
s32 func_004EED78(s32, s32);
extern s32 D_003D2FC8_[];
#define D_003D2FC8 (D_003D2FC8_[0])

/* Destructor: installs this class's method table, returns its pool cell and runs the base
   destructor. */
void func_004EEAD8(Type1 *self, s32 flags) {
    self->f4 = &D_003D2FC8;
    func_004EED78(self->f2C, self->f28);
    func_004EE6E8(self, flags);
}
