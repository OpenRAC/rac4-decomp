#include "common.h"
#include "names/levels.h"

// Call handler +0x10 of the table at +0x8: 0 without a table, 1 without the handler.

typedef struct X509Lookup X509Lookup;

typedef struct X509LookupMethod {
    char _p0[0x10];
    s32 (*init)(X509Lookup *arg0);
    s32 (*f14)(X509Lookup *arg0);
    s32 (*f18)(X509Lookup *arg0);
} X509LookupMethod;

struct X509Lookup {
    s32 f0;
    s32 f4;
    X509LookupMethod *method;
};

/* Runs the lookup type init handler; returns 0 without a type and 1 without a handler. */
s32 X509_LOOKUP_init(X509Lookup *lookup) {
    if (lookup->method == 0) {
        return 0;
    }
    if (lookup->method->init == 0) {
        return 1;
    }
    return lookup->method->init(lookup);
}
