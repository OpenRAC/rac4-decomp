/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/resident_data.h"

extern s32 voice_vu_mode[];
extern void func_00147738(s32 arg0);

/* Records arg0 in `voice_vu_mode`; mode 2 calls func_00147738(0), modes 0-4 return 0, others clear it and return -1. */
s32 func_001475D0(s32 arg0) {
    s32 ret = 0;

    voice_vu_mode[0] = arg0;
    switch (arg0) {
    case 0:
    case 1:
    case 3:
    case 4:
        break;
    case 2:
        func_00147738(0);
        break;
    default:
        voice_vu_mode[0] = 0;
        ret = -1;
        break;
    }
    return ret;
}
