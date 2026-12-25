/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
};

s32 func_00161118(s32);
s32 func_00161128();

/* Reply callback for a network request: if the stored value at D_00173AEC is not negative,
   replaces it with the word at +4 of the reply. */
void func_0015D6C8(Type1 *reply) {
    if (func_00161128() >= 0) {
        func_00161118(reply->f4);
    }
}
