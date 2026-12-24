/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0011A8A0(const char *, const char *) __attribute__((pure));
extern s32 func_01EE38EC(s32);
extern s32 func_01EE3960(s32);
extern char *func_01EE3A98(s32);
extern char *func_01EE3AAC(s32);
extern void func_01F0C090(char *, s32);
extern char D_0019E5D8[];
extern char D_0019E610[];
extern char D_0019E628[];
extern char *D_0016E3B0[];

/* Reads a node's child list, finds the one with the wanted name and returns which of 23 known values it holds (1 by default). */
s32 func_01F0A710(s32 arg0, s32 node)
{
    s32 result = 1;
    s32 i;
    char *value;

    if (node == 0 || func_0011A8A0(D_0019E610, func_01EE3A98(node)) != 0) {
        func_01F0C090(D_0019E5D8, 0xD3);
    }
    for (node = func_01EE3960(node); node != 0; node = func_01EE38EC(node)) {
        if (func_01EE3A98(node) != 0 && func_0011A8A0(D_0019E628, func_01EE3A98(node)) == 0) {
            break;
        }
    }
    if (node == 0 || func_0011A8A0(D_0019E628, func_01EE3A98(node)) != 0) {
        func_01F0C090(D_0019E5D8, 0xDF);
    }
    if (node != 0) {
        value = func_01EE3AAC(func_01EE3960(node));
        for (i = 0; i < 0x17; i++) {
            if (value != 0 && func_0011A8A0(value, D_0016E3B0[i]) == 0) {
                result = i;
                break;
            }
        }
    }
    return result;
}
