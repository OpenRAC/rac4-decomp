#include "common.h"
#include "names/levels.h"

// Clear +0xB78, +0xB7C and +0xF7C, then call func_L00_007162A0.

typedef struct Type1 {
    char _p0[0xB78];
    s32 fB78;
    u8 fB7C;
    char _pB7D[0xF7C - 0xB7D];
    s32 fF7C;
} Type1;

extern void func_L00_007162A0(Type1 *arg0);

/* Drops the source pointer, empties the buffer and length and rewraps. */
void mp_text_box_clear_text(Type1 *box) {
    box->fB78 = 0;
    box->fB7C = 0;
    box->fF7C = 0;
    func_L00_007162A0(box);
}
