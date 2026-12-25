#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/level_01.h"
extern void func_L01_00477F60();
extern void func_00449A28(void *, void (*)(), s32);
void func_L01_00478230(s32 arg0) {
    func_00449A28(&draw_callbacks, func_L01_00477F60, arg0);
}
