#include "common.h"
#include "names/levels.h"

extern void func_0051E240(void);
extern void func_L00_00519040(void *);

/* Installs the built-in DH method as the factory for new DH objects and returns 1. */
s32 dh_register_default_method(void) {
    func_L00_00519040(func_0051E240);
    return 1;
}
