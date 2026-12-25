/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

typedef struct Bignum Bignum;
struct Bignum {
    s32 words;
    char _p4[0xC];
    s32 flags;
};

s32 func_004FAD28(void *);

/* Frees a bignum: the words unless flag 2 marks them static, and the struct if flag 1 says it
   was allocated. Also sets flag 0x8000. */
void bn_free(Bignum *bn) {
    if (bn == NULL) return;
    if (bn->words != 0 && !(bn->flags & 2)) {
        func_004FAD28((void *)bn->words);
    }
    bn->flags |= 0x8000;
    if (bn->flags & 1) func_004FAD28(bn);
}
