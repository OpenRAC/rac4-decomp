#include "common.h"

extern void func_00680A40(void **arg0);
extern void *D_004B41D8[];

/* Installs the method table D_004B41D8 in the object and calls func_00680A40; probably a
   destructor. */
void func_L00_00680CE8(void **object) {
    *object = D_004B41D8;
    func_00680A40(object);
}
