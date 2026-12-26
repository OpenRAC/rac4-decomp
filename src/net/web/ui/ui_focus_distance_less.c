/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern double func_00130E90(double, double);
extern s32 func_001314C0(double);

/* Returns whether the first distance is less than the second at a resolution of one eighth. */
s32 ui_focus_distance_less(double a, double b) {
    s32 temp_s2;
    double temp_s0;
    double temp_s1;

    temp_s0 = 8.0;
    temp_s1 = b;
    temp_s2 = func_001314C0(func_00130E90(a, temp_s0));
    return temp_s2 < func_001314C0(func_00130E90(temp_s1, temp_s0));
}
