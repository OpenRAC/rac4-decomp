#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u8 pad0[0x68];
    s32 f68;
    void *f6C[1];
} Type1;

extern s32 func_0069CC48(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_007162A0(void *arg0);

/* Sets the flags on every line element and rewraps the text if any accepted them; returns
   whether any did. */
s32 mp_text_box_set_element_flags(Type1 *box, s32 flags, s32 value) {
    s32 result = 0;
    s32 i;
    for (i = 0; i < box->f68; i++) {
        result |= func_0069CC48(box->f6C[i], flags, value) != 0;
    }
    if (result == 1) {
        func_L00_007162A0(box);
    }
    return result;
}
