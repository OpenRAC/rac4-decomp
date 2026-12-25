/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    void *f0;
    char _p4[0x204];
    s32 f208;
};

s32 web_get_heap();
s32 func_01EF0550(s32, s32);
s32 func_01F0A6A4(void *);
extern s32 D_0016FF28[];
extern s32 D_00170F58[];

/* Destroys a form handler: frees its buffer at 0x208, and frees the handler itself when bit 0 of
   `flags` is set. */
void func_01F0A318(Type1 *handler, s32 flags) {
    handler->f0 = D_00170F58;
    if (handler->f208 != 0) {
        func_01EF0550(web_get_heap(), handler->f208);
    }
    handler->f0 = D_0016FF28;
    if (flags & 1) {
        func_01F0A6A4(handler);
    }
}
