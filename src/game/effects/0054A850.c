#include "common.h"

extern void func_00420E20(s32 arg0, s32 arg1);

/* Passes its second and third arguments to func_00420E20, which makes the moby the owner of the
   effect object. The first argument is unused. */
void func_0054A850(s32 unused, s32 owner_moby, s32 target) {
    func_00420E20(owner_moby, target);
}
