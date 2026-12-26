#include "common.h"
#include "names/level_01.h"

s32 sign_marker_activation_interface __attribute__((section(".sdata"))) = 0;
s32 sign_marker_progress_interface __attribute__((section(".sdata"))) = 0;

/* from rac3-decomp's func_L01_003A4938 */
s32 *func_L01_00492C60(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 20:
        *size = 8;
        return &sign_marker_progress_interface;
    case 19:
        *size = 12;
        return &sign_marker_activation_interface;
    }
    return 0;
}
