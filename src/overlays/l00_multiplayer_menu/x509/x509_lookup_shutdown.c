#include "common.h"
#include "names/levels.h"

// Call handler +0x14 of the table at +0x8: -1 without a table, 1 without the handler.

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

/* Runs the lookup type shutdown handler; returns -1 without a type and 1 without a handler. */
s32 X509_LOOKUP_shutdown(Type1 *lookup) {
    if (lookup->f8 == 0) {
        return -1;
    }
    if (lookup->f8->f14 == 0) {
        return 1;
    }
    return lookup->f8->f14(lookup);
}
