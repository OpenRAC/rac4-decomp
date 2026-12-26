#include "common.h"
#include "names/level_00.h"

extern void func_00680A40(void **arg0);
extern void *curve_color4_vtable[];

/* Installs the method table `curve_color4_vtable` in the object and calls func_00680A40; probably a
   destructor. */
void func_L00_00680D18(void **object) {
    *object = curve_color4_vtable;
    func_00680A40(object);
}
