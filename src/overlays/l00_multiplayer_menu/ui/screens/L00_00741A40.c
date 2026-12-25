#include "common.h"

// Set +0x265 and +0x26C, clear +0x266, then call func_L00_007410B8.

typedef struct MpKeyboardState {
    char _p0[0x265];
    u8 f265;
    u8 f266;
    char _p267[0x26C - 0x267];
    s32 f26C;
} MpKeyboardState;

extern void func_L00_007410B8(MpKeyboardState *arg0);

/* Sets the key state bytes at +0x265 and +0x26C to 1, clears +0x266 and relabels the keys. */
void func_L00_00741A40(MpKeyboardState *keyboard) {
    keyboard->f265 = keyboard->f26C = 1;
    keyboard->f266 = 0;
    func_L00_007410B8(keyboard);
}
