#include "common.h"
#include "pal/l01_callback_head.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
extern void scoped_rifle_shot_draw();
extern void func_00449A28(void *, void (*)(), s32);
void func_L01_004179C0(s32 arg0) {
    func_00449A28(&draw_callbacks, scoped_rifle_shot_draw, arg0);
}
