/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    char _p0[0x30C8];
    void *f30C8;
    s32 f30CC;
} Type1;
extern void func_01EED528(s32);
extern void func_01F0C090(void *, s32);
extern void func_01F09FFC(void *, s32, s32);
extern Type1 *D_0016E4B0;
extern char D_0019C480[];

/* Returns the session object, complaining when the module or the session is missing. */
static inline void *session(void) {
    if (D_0016E4B0 == 0) {
        func_01F0C090(D_0019C480, 0x6C2);
    }
    if (D_0016E4B0->f30C8 == 0) {
        func_01F0C090(D_0019C480, 0x6C3);
    }
    return D_0016E4B0->f30C8;
}

/* Forwards the request to the session object once the module is started. */
void func_01EEFB78(s32 a0, s32 a1) {
    if (D_0016E4B0->f30CC == 0) {
        func_01EED528(0x1F);
        if (D_0016E4B0->f30CC == 0) {
            func_01F0C090(D_0019C480, 0x6BE);
            return;
        }
    } else {
        func_01F09FFC(session(), a0, a1);
    }
}
