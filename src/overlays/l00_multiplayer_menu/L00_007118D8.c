#include "common.h"

typedef struct Type1 {
    u8 pad0[0x60];
    s32 f60;
    u8 pad64[0x1400];
    u8 f1464[0x44];
    s32 f14A8;
    s32 f14AC;
} Type1;

/* Moves the cursor to arg1, then to the nearest free entry before it, else after it (-1 if none). */
void func_L00_007118D8(Type1 *arg0, s32 arg1) {
    if (arg1 >= 0 && arg1 < arg0->f60) {
        arg0->f14A8 = arg1;
    }
    if (arg0->f1464[arg0->f14A8] == 1) {
        while (arg0->f14A8 > 0) {
            arg0->f14A8--;
            if (arg0->f1464[arg0->f14A8] == 0) {
                arg0->f14AC = arg0->f14A8;
                return;
            }
        }
        while (arg0->f14A8 < arg0->f60 - 1) {
            arg0->f14A8++;
            if (arg0->f1464[arg0->f14A8] == 0) {
                arg0->f14AC = arg0->f14A8;
                return;
            }
        }
        arg0->f14A8 = -1;
    }
    arg0->f14AC = arg0->f14A8;
}
