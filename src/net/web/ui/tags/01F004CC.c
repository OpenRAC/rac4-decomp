/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

typedef struct { u8 pad0[8]; s32 f8; } Node;
typedef struct {
    u8 pad0[0x10]; s32 f10; u8 pad14[0x80-0x14];
    Node *f80; u8 pad84[0xBC-0x84]; s32 fBC;
    u8 padC0[0xC4-0xC0]; s32 fC4; u8 padC8[0xCC-0xC8]; s32 fCC;
    u8 padD0[0xD4-0xD0]; s32 fD4;
} S;
extern s32 func_01EF0550(s32, s32);
/* Empties the object: clears +0x10 and, when the count at +0xC4 is positive, the count and
   related words. Returns 1. */
s32 func_01F004CC(S *self) {
    s32 i, n;
    self->f10 = 0;
    i = 0;
    n = self->fC4;
    if (n > 0) {
        do {
            func_01EF0550(self->f80->f8, ((s32 *)self->fCC)[i]);
            i++;
            n = self->fC4;
        } while (i < n);
    }
    if (self->fC4 > 0) {
        func_01EF0550(self->f80->f8, self->fCC);
        self->fCC = 0;
        func_01EF0550(self->f80->f8, self->fD4);
        self->fD4 = 0;
        self->fC4 = 0;
        self->fBC = 0;
    }
    return 1;
}
