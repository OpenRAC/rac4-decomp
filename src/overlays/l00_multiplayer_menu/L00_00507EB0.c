/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CC0B0). */
extern s32 func_L00_00507E88(void *);

s32 func_L00_00507EB0(void *arg0, void *arg1) {
    s32 ret = 0;
    if (arg1 == 0) {
        return 0;
    }
    switch (func_L00_00507E88(arg1)) {
    case 6: ret = 0x31; break;
    case 0x74: ret = 0x12; break;
    case 0x1C: ret = 0x44; break;
    }
    switch ((s32)arg0) {
    case 6: ret |= 0x100; break;
    case 0x200: ret |= 0x200; break;
    }
    if (func_L00_00507D70(arg1) <= 0x200) {
        ret |= 0x1000;
    }
    return ret;
}
