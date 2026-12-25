#include "common.h"
#include "names/levels.h"

// Call handler +0x18 of the table at +0x8 while +0x4 is clear, else return 0.

typedef struct Type1 Type1;

typedef struct Type2 {
    char _p0[0x10];
    s32 (*f10)(Type1 *arg0);
    s32 (*f14)(Type1 *arg0);
    s32 (*f18)(Type1 *arg0);
} Type2;

struct Type1 {
    s32 f0;
    s32 f4;
    Type2 *f8;
};

/* Runs the lookup type control handler if there is one and the word at offset 4 is clear;
   otherwise returns 0. */
s32 X509_LOOKUP_ctrl(Type1 *lookup) {
    if (lookup->f8 == 0 || lookup->f8->f18 == 0 || lookup->f4 != 0) {
        return 0;
    }
    return lookup->f8->f18(lookup);
}
