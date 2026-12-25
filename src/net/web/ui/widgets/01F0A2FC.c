/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 {
    s32 *f0;
    char _p4[0x204];
    s32 f208;
    s32 f20C;
    s32 f210;
} Type1;

extern s32 D_00170F58[];

/* Constructs a form handler: sets its class table and clears three words. */
void func_01F0A2FC(Type1 *handler) {
    handler->f0 = D_00170F58;
    handler->f208 = 0;
    handler->f20C = 0;
    handler->f210 = 0;
}
