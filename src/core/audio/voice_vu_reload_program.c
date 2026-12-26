/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_vu_mode[];
extern void voice_vu_load_transform_program(s32 arg0);

/* Dispatches on the mode stored in `voice_vu_mode`: modes 1 and 3 call `voice_vu_load_transform_program`(0), modes 0, 2
   and 4 return 0, others clear it and return -1. */
s32 voice_vu_reload_program(void) {
    s32 ret = 0;

    switch (voice_vu_mode[0]) {
    case 0:
    case 2:
    case 4:
        break;
    case 1:
    case 3:
        voice_vu_load_transform_program(0);
        break;
    default:
        voice_vu_mode[0] = 0;
        ret = -1;
        break;
    }
    return ret;
}
