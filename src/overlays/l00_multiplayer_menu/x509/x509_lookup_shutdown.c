#include "common.h"
#include "names/levels.h"

// Call handler +0x14 of the table at +0x8: -1 without a table, 1 without the handler.

typedef struct X509Lookup X509Lookup;

typedef struct X509LookupMethod {
    char _p0[0x10];
    s32 (*f10)(X509Lookup *arg0);
    s32 (*shutdown)(X509Lookup *arg0, s32 command, const char *name, s32 type, char **result);
    s32 (*f18)(X509Lookup *arg0);
} X509LookupMethod;

struct X509Lookup {
    s32 f0;
    s32 f4;
    X509LookupMethod *method;
};

/* Runs the lookup type shutdown handler; returns -1 without a type and 1 without a handler. */
s32 X509_LOOKUP_shutdown(X509Lookup *lookup, s32 command, const char *name, s32 type, char **result) {
    if (lookup->method == 0) {
        return -1;
    }
    if (lookup->method->shutdown == 0) {
        return 1;
    }
    return lookup->method->shutdown(lookup, command, name, type, result);
}
