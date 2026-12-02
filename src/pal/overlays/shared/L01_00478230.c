#include "common.h"
#include "pal/l01_callback_head.h"
extern void func_L01_00477F60();
extern void func_00449A28(void *, void (*)(), s32);
void func_L01_00478230(s32 arg0) {
    func_00449A28(&D_00222B9C, func_L01_00477F60, arg0);
}
