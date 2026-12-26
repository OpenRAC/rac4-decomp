#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 trace_min_site_second_value_view[];
extern s32 trace_min_site_third_value_view[];
extern s32 trace_min_site_first_value_view[];
extern u32 trace_min_site_lowest_view[];
#define D_00477198 (D_00477198_[0])
#define D_0047719C (D_0047719C_[0])
#define D_004771A0 (D_004771A0_[0])
#define D_004A31D0 (D_004A31D0_[0])

/* Keeps the four arguments if the first is below the lowest value seen so far. Returns 0. */
s32 trace_min_site(u32 site, s32 arg1, s32 arg2, s32 arg3) {
    if (site < (u32) trace_min_site_lowest) {
        trace_min_site_lowest = site;
        trace_min_site_first_value = arg1;
        trace_min_site_second_value = arg2;
        trace_min_site_third_value = arg3;
    }
    return 0;
}
