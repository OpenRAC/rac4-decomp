#include "common.h"

extern void func_00421800(void *, f32, f32);

/* Passes the moby and two values on to func_00421800. */
void func_00421AB8(void *moby, f32 progress, f32 scale) {
    func_00421800(moby, progress, scale);
}
