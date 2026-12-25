#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 D_21DA24;
extern char net_config_init[];
s32 func_00157738(void *, void *);
void func_00157888(s32);
/* Calls func_00157738 on the block at D_21DA24, then func_00157888 on `current_level`, and returns the first result. */
s32 func_001579A0(void) {
    s32 temp_s0;
    s32 p;

    p = D_21DA24;
    temp_s0 = func_00157738((void *)(*(s32 *)(p + 8) + p), net_config_init);
    func_00157888(current_level);
    return temp_s0;
}
