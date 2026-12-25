/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xBC];
    s32 fBC;
};

s32 func_L41_004119A8(s16);

/* Passes the word at +0xBC of the object, truncated to 16 bits (probably a class id), to another
   function. */
void func_L41_00411C00(Type1 *moby) {
    func_L41_004119A8(moby->fBC);
}
