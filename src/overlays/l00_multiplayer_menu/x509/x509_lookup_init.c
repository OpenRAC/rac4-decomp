#include "common.h"
#include "names/levels.h"

// Call handler +0x10 of the table at +0x8: 0 without a table, 1 without the handler.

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

/* Runs the lookup type init handler; returns 0 without a type and 1 without a handler. */
s32 X509_LOOKUP_init(Type1 *lookup) {
    if (lookup->f8 == 0) {
        return 0;
    }
    if (lookup->f8->f10 == 0) {
        return 1;
    }
    return lookup->f8->f10(lookup);
}
