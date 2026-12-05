#include "common.h"

typedef struct {
    u8 f0[0x60];
    s32 f60;
    char f64[0x40][0x50];
    u8 f1464[0x40];
    u8 f14A4;
    s32 f14A8;
    s32 f14AC;
} Type1;

extern s32 func_L00_007647B0(s32 identifier);

// Moves the menu selection past entries flagged 1 and plays a sound if it changes.
s32 func_L00_00711708(Type1 *arg0, s32 arg1) {
    s32 i;

    i = (arg0->f14AC = arg0->f14A8);
    if (arg1 == 3) {
        do {
            if (i > 0) {
                i--;
            } else if (arg0->f14A4 == 1) {
                i = arg0->f60 - 1;
            } else {
                i = arg0->f14A8;
                break;
            }
        } while (arg0->f1464[i] == 1);
    } else if (arg1 == 4 || arg1 == 7) {
        do {
            if (i < arg0->f60 - 1) {
                i++;
            } else if (arg0->f14A4 == 1) {
                i = 0;
            } else {
                i = arg0->f14A8;
                break;
            }
        } while (arg0->f1464[i] == 1);
    }

    if (i != arg0->f14A8) {
        arg0->f14A8 = i;
        func_L00_007647B0(5);
        return 1;
    }
    return 0;
}
