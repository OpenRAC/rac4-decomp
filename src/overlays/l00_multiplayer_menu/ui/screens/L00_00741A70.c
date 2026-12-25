#include "common.h"

// Clear +0x265, +0x266 and +0x26C, then call func_L00_007410B8.

typedef struct MpKeyboardModes {
    char _p0[0x265];
    u8 f265;
    u8 f266;
    char _p267[0x26C - 0x267];
    s32 f26C;
} MpKeyboardModes;

extern void func_L00_007410B8(MpKeyboardModes *arg0);

/* Clears the key state at +0x265, +0x266 and +0x26C and relabels the keys. */
void func_L00_00741A70(MpKeyboardModes *keyboard) {
    keyboard->f26C = 0;
    keyboard->f265 = 0;
    keyboard->f266 = 0;
    func_L00_007410B8(keyboard);
}
