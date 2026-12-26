#include "common.h"
#include "names/levels.h"

extern void func_0051E240(void);
extern void dh_set_default_method_getter(void *);

/* Installs the built-in DH method as the factory for new DH objects and returns 1. */
s32 dh_register_default_method(void) {
    dh_set_default_method_getter(func_0051E240);
    return 1;
}
