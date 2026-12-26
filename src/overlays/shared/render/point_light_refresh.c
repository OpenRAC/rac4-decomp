/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 point_light_collect_instances(s32);
s32 func_L00_005CC350();

/* Calls func_L00_005CC350, then rebuilds the lit instance lists of the light. */
void point_light_refresh(s32 light_index) {
    func_L00_005CC350();
    point_light_collect_instances(light_index);
}
