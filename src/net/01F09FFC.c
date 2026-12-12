/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls -fno-schedule-insns */
#include "common.h"

extern s32 func_01F09CAC(const void *entry, const char *name);
extern void func_01F09D00(void *arg0, s32 arg1, s32 arg2);
extern s32 func_01F09EFC(char *arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019E5C0[];

// Look through the five 8-byte slots for one that accepts the name and set it there; report a bad call or no free slot.
void func_01F09FFC(char *slots, s32 name, s32 value) {
    s32 i;
    s32 found;

    if (name == 0 || value == 0) {
        func_01F0C090(D_0019E5C0, 0x8F);
    }
    for (i = 0; i < 5; slots += 8) {
        func_01F09CAC(slots, (const char *)name);
        found = func_01F09EFC(slots);
        i++;
        if (found != 0) {
            func_01F09D00(slots, name, value);
            return;
        }
    }
    func_01F0C090(D_0019E5C0, 0xA5);
}
