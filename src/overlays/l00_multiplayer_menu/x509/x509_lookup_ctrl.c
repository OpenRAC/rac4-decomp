#include "common.h"
#include "names/levels.h"

// Call handler +0x18 of the table at +0x8 while +0x4 is clear, else return 0.

typedef struct X509Lookup X509Lookup;

typedef struct X509LookupMethod {
    char _p0[0x10];
    s32 (*f10)(X509Lookup *arg0);
    s32 (*f14)(X509Lookup *arg0);
    s32 (*ctrl)(X509Lookup *arg0, s32 type, void *name, void *object);
} X509LookupMethod;

struct X509Lookup {
    s32 f0;
    s32 skip;
    X509LookupMethod *method;
};

/* Runs the lookup type control handler if there is one and the word at offset 4 is clear;
   otherwise returns 0. */
s32 X509_LOOKUP_ctrl(X509Lookup *lookup, s32 type, void *name, void *object) {
    if (lookup->method == 0 || lookup->method->ctrl == 0 || lookup->skip != 0) {
        return 0;
    }
    return lookup->method->ctrl(lookup, type, name, object);
}
