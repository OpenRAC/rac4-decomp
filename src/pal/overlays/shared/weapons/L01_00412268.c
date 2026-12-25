#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/level_01.h"
extern void func_L01_00411FE8(void);
extern void func_00449A28(void *, void (*)(), s32);
void func_L01_00412268(s32 arg0) {
    func_00449A28(&draw_callbacks, func_L01_00411FE8, arg0);
}
