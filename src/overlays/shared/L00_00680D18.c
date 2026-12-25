#include "common.h"

extern void func_00680A40(void **arg0);
extern void *D_004B41C0[];

/* Installs the method table D_004B41C0 in the object and calls func_00680A40; probably a
   destructor. */
void func_L00_00680D18(void **object) {
    *object = D_004B41C0;
    func_00680A40(object);
}
