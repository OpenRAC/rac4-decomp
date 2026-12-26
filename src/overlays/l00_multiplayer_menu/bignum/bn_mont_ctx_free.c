/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x50];
    s32 flags;
};

void func_004FAD28(void *);
void bn_free(s32);

/* Frees the three big numbers of a Montgomery context, and the context itself if it was heap
   allocated. */
void BN_MONT_CTX_free(Type1 *mont) {
    bn_free((void *)((u8 *)mont + 0xC));
    bn_free((void *)((u8 *)mont + 0x20));
    bn_free((void *)((u8 *)mont + 0x34));
    if (mont->flags & 1) {
        func_004FAD28(mont);
    }
}
