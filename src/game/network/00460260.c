#include "common.h"

void func_00155BF0();                                  /* extern */
extern s32 func_00460098(s32 *);

/* Releases an IOP module, calls func_00155BF0 and returns 1. */
s32 func_00460260(s32 *module_id) {
    func_00460098(module_id);
    func_00155BF0();
    return 1;
}
