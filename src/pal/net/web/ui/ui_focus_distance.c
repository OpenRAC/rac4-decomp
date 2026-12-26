/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char str_navigation_cpp_pal[];
extern void assert_fail(char *, s32);
extern double func_00131918(float);
extern s32 func_001313B8(double, double);
extern double func_00130E28(double, double);
extern s32 func_001314C0(double);
extern double func_00131408(s32);
extern double libm_pow(double, double);
extern double func_00130DD0(double, double);
extern double func_00136168(double);
extern float func_00131628(double);

/* Scores how far a point is from (x0, y0) for focus movement: an offset across the movement
   direction beyond the margin is first stretched by step, then the straight-line distance is
   returned. */
float ui_focus_distance(s32 x0, s32 y0, s32 x1, s32 y1, s32 direction, s32 margin, s32 step) {
    double d;

    switch (direction) {
    case 0:
    case 1:
        if (x1 < x0 - margin) {
            d = func_00131918(x0 - x1);
            if (func_001313B8(d, 0.0) < 0) {
                d = func_00130E28(0.0, d);
            }
            x1 -= func_001314C0(d) * step;
        } else if (x0 + margin < x1) {
            d = func_00131918(x1 - x0);
            if (func_001313B8(d, 0.0) < 0) {
                d = func_00130E28(0.0, d);
            }
            x1 += func_001314C0(d) * step;
        }
        break;
    case 2:
    case 3:
        if (y1 < y0 - margin) {
            d = func_00131918(y0 - y1);
            if (func_001313B8(d, 0.0) < 0) {
                d = func_00130E28(0.0, d);
            }
            y1 -= func_001314C0(d) * step;
        } else if (y0 + margin < y1) {
            d = func_00131918(y0 - y1);
            if (func_001313B8(d, 0.0) < 0) {
                d = func_00130E28(0.0, d);
            }
            y1 += func_001314C0(d) * step;
        }
        break;
    default:
        assert_fail(str_navigation_cpp_pal, 0x5B);
        break;
    }
    return func_00131628(func_00136168(func_00130DD0(libm_pow(func_00131408(x1 - x0), 2.0),
                                                     libm_pow(func_00131408(y1 - y0), 2.0))));
}
